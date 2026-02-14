#include "vex.h"

using namespace vex;
brain Brain;
controller controller1 = controller(primary);


// ------------------------------------------------------------------------
//        Other subsystems: motors, sensors and helper functions definition
// ------------------------------------------------------------------------
motor intakeMotor1 = motor(PORT17, ratio6_1, true);
motor intakeMotor2 = motor(PORT15, ratio6_1, false);
motor_group intakeMotor = motor_group(intakeMotor1, intakeMotor2);

motor scoreMotor = motor(PORT18, ratio6_1, true);

optical scoreOptical = optical(SCORE_OPTICAL_PORT); // assign to -1 if not used
optical matchloadOptical = optical(-1); 

distance frontDistanceSensor = distance(FRONT_DISTANCE_PORT);
distance backDistanceSensor = distance(BACK_DISTANCE_PORT);

digital_out matchLoadPiston = digital_out(Brain.ThreeWirePort.A);
digital_out WingPiston = digital_out(Brain.ThreeWirePort.B);

void intake(int voltage)
{
  scoreMotor.stop(hold);
  intakeMotor.spin(forward, voltage, volt);
  if (voltage < 0) scoreMotor.spin(reverse, 2, volt);
  if (voltage == 0) 
  {
    intakeMotor.stop(brake);
    scoreMotor.stop(brake);
  }
}

void score(int voltage){
  intakeMotor.spin(forward, 12, volt);
  scoreMotor.spin(forward, voltage, volt);
}

bool matchColor(optical sensor){
  if (teamColor == 0 || !sensor.installed()) {
    return true; // color sorting disabled
  }

  if (!sensor.isNearObject()) return true; // no object detected
  // read color from optical sensor
  color r = sensor.color();
  if ( (r == color::red && teamColor == 2) ||  (r == color::blue && teamColor == 1))  {
    return false; // wrong color
  }
  
  return true; 
}

bool WingUp = false;
void setWing(bool descore){
  WingPiston.set(!descore);
  WingUp = !descore;
}

bool matchLoadUp = true;
void setMatchload(bool down)
{
  matchLoadPiston.set(down); 
  matchLoadUp = !down;
}


void additionalSetupAuton() {
  if(scoreOptical.installed()) {
    scoreOptical.setLight(ledState::on);
    scoreOptical.setLightPower(100, percent);
  }
  if(matchloadOptical.installed()) {
    matchloadOptical.setLight(ledState::on);
    matchloadOptical.setLightPower(100, percent);
  }
}

void additionalSetupDriver() {
  if(scoreOptical.installed()) {
    scoreOptical.setLight(ledState::off);
  }
  if(matchloadOptical.installed()) {
    matchloadOptical.setLight(ledState::off);
  }
  intake(0);
}

// ------------------------------------------------------------------------
//              Button controls
// ------------------------------------------------------------------------
void buttonL1Action() {
  while(controller1.ButtonL1.pressing()){
    if (controller1.ButtonR2.pressing()) // R2: modifier for bottom score
    {
      //  score bottom 
      intake(-8);
    }
    else intake();
    wait(50, msec);
  }
  intake(0);
  chassis.stop(coast);
}

void buttonL2Action() {
  if (controller1.ButtonR1.pressing()){ // for matchload to eject balls
    score();
    waitUntil(!controller1.ButtonL2.pressing());
    intake();
    return;
  }
  while(controller1.ButtonL2.pressing()){
      if (controller1.ButtonR2.pressing()) score(6); // R2: modifier for middle score
      else score();
    wait(50, msec);
  }
  intake(0);
  chassis.stop(coast);
}

void buttonR1Action(){
  setMatchload(true);
  intake();
  chassis.stop(hold);

  while(controller1.ButtonR1.pressing()){
    wait(100, msec);
  }
  intake(0);
  float d = chassis.frontSensor.objectDistance(distanceUnits::in);
  if ( d > 0 && d < 10) 
  {
    chassis.drive(-10, chassis.getHeading(), 1);
  }
  setMatchload(false);
  chassis.stop(coast);
}

void buttonR2Action()
{
  chassis.stop(hold);
  controller1.rumble(".");
  setWing();
  while(controller1.ButtonR2.pressing()){
    wait(50, msec);
  }
  setWing(false);
  chassis.stop(coast);
}
void buttonLeftAction()
{
  // disable button if in auton test mode
  if (autonTestMode) return; 

 // changeTeamColor();
}

void buttonDownAction()
{
  // disable button if in auton test mode
  if (autonTestMode) return; 

  intake(-8);
  waitUntil(!controller1.ButtonDown.pressing());
  intake(0);
  chassis.stop(coast);
}

bool buttonXPressedOnce = false;
void buttonXAction()
{
  // disable button if in auton test mode b/c auton test mode buttons do the same thing
  if (autonTestMode) return; 
  if (!buttonXPressedOnce) {
    buttonXPressedOnce = true;
    skillAuton();
  }
}

void buttonUpAction(){

}

void buttonRightAction(){
  if (autonTestMode) return; 

  if(matchLoadUp) 
  {
    setMatchload();
    matchLoadUp = false;
  }
  else
  {
    setMatchload(false);
    matchLoadUp = true;
  }
}

void buttonBAction(){
  chassis.checkStatus();
}

void buttonAAction()
{
  quickTestCode();
}

void buttonYAction()
{

}



// ------------------------------------------------------------------------
//               Robot configuration
// ------------------------------------------------------------------------

motor leftMotor1 = motor(LEFT_PORT1, ratio18_1, true);
motor leftMotor2 = motor(LEFT_PORT2, ratio6_1, true);
motor leftMotor3 = motor(LEFT_PORT3, ratio6_1, true);

motor rightMotor1 = motor(RIGHT_PORT1, ratio18_1, false);
motor rightMotor2 = motor(RIGHT_PORT2, ratio6_1, false);
motor rightMotor3 = motor(RIGHT_PORT3, ratio6_1, false);

//uses middle motor encoder for position bc first one is 5.5 watt
Drivetrain chassis(
  //Left Motors:
  motor_group(leftMotor2, leftMotor1, leftMotor3),
  //Right Motors:
  motor_group(rightMotor2, rightMotor1, rightMotor3),
  //Inertial Sensor:
  inertial(INERTIAL_PORT)
);

void setChassisDefaults()
{
  // Set drivetrain parameters if needed
  // chassis.setMaxVoltage(10, 6, 10);
  chassis.setDistanceSensors(frontDistanceSensor, backDistanceSensor);
}

// 0: double arcade drive, 1: single aracde, 2: tank drive
// -1: disable drive
int drive_mode = 0;
void changeDriveMode(){
  controller1.rumble("-");
  drive_mode = (drive_mode +1)%3;
    switch (drive_mode) {
    case 0:
      printControllerScreen("Double Arcade");
      break;
    case 1:
      printControllerScreen("Single Arcade");
      break;
    case 2:
      printControllerScreen("Tank Drive");
      break;
    }
}

bool driverControlStarted = false;

// This is the user control function.
// It is called when the driver control period starts.
void usercontrol(void) {
  // Exits the autonomous menu.
  exitAuton();
  additionalSetupDriver();
  driverControlStarted = true;

  // This loop runs forever, controlling the robot during the driver control period.
  while (1) {
    switch (drive_mode) {
    case 0: // double arcade
      chassis.controlArcade(controller1.Axis2.position(), controller1.Axis4.position());
      break;
    case 1: // single arcade
      chassis.controlArcade(controller1.Axis2.position(), controller1.Axis1.position());
      break;
    case 2: // tank drive
      chassis.controlTank(controller1.Axis3.position(), controller1.Axis2.position());    
      break;
    }

    // This wait prevents the loop from using too much CPU time.
    wait(20, msec);
   } 
}

void setupButtonMapping() {
  controller1.ButtonL1.pressed(buttonL1Action);
  controller1.ButtonL2.pressed(buttonL2Action);
  controller1.ButtonR2.pressed(buttonR2Action);
  controller1.ButtonR1.pressed(buttonR1Action);
  controller1.ButtonLeft.pressed(buttonLeftAction);
  controller1.ButtonUp.pressed(buttonUpAction);
  controller1.ButtonDown.pressed(buttonDownAction);
  controller1.ButtonRight.pressed(buttonRightAction);

  controller1.ButtonA.pressed(buttonAAction);
  controller1.ButtonY.pressed(buttonYAction);
  controller1.ButtonX.pressed(buttonXAction);
  controller1.ButtonB.pressed(buttonBAction);
}


// ------------------------------------------------------------------------
//              Quick Test Code
// ------------------------------------------------------------------------

// Add any code here for quick testing during driver control.
void quickTestCode()
{
   // Disable button if in auton test mode, config mode, or in competition mode.
  if (autonTestMode  || endGameTimerEnabled) return; 
  wait(300, msec);
  if (controller1.ButtonA.pressing()) return; // Only trigger single press.
  additionalSetupAuton();
  buttonXPressedOnce = true;
  setWing(false);

  double t1 = Brain.Timer.time(sec);
  printControllerScreen("Running test...");

  // Write code here:
  driverControlStarted = false;

  skillAuton();

  double t2 = Brain.Timer.time(sec);
  char timeMsg[30];
  sprintf(timeMsg, "run 2 time: %.1f", t2-t1);
  printControllerScreen(timeMsg);
  additionalSetupDriver();
  chassis.stop(hold);
  wait(500, msec);
  chassis.stop(coast); 
}
