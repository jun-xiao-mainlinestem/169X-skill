#include "vex.h"

int currentAutonSelection = 0;        // Current auton selection.

// ----------------------------------------------------------------------------
//             Helper Functions
// ----------------------------------------------------------------------------

// Assume the robot is facing left or right.
void driveToMatchload(int side, bool backward)
{
  if (backward)
  {
    float d;
    if (side == -1) d = -SIDEWALL_DISTANCE - 0.5; // Left
    if (side == 1) d = - SIDEWALL_DISTANCE   ;  // Right
    chassis.drive(d,  -90*side, 2, true);
    setMatchload();
  }
  else 
  {
    float d = SIDEWALL_DISTANCE_FRONT;
    if (side == 1) d = d -2;
    chassis.drive(d, 90*side, 2, true);
    setMatchload();
  }
  chassis.turn(180, 10, 10);
}

// Assume the robot is facing the match load.
void getMatchloads(){
  if(matchLoadUp) 
  {
    setMatchload();
    wait(300, msec);
  }
  intake();

  chassis.drive(10, 10, chassis.targetHeading, 6, 1, true);  // Tune the distance.
  if (driverControlStarted) waitUntil(controller1.ButtonX.pressing());
  else 
  {
    wait(400, msec);
    chassis.driveWithVoltage(-3, -3);
    wait(100, msec);
    chassis.driveWithVoltage(5, 5);
    wait(200, msec); 
    chassis.stop(hold);
    wait(500, msec); //tune the time for all the matchloads to drop
  }
}

void scoreUntilDone(bool matchloadDown, int waitingTime = 1000){
  score();
  
  // align better with long goal
  chassis.driveWithVoltage(-6, -6);
  wait(500, msec);
  chassis.stop(hold);

  setMatchload(matchloadDown);
  if (driverControlStarted) waitUntil(controller1.ButtonX.pressing());
  else wait(waitingTime, msec);
  intake(0);  
}


void scoreMatchloads()
{
  int h = chassis.targetHeading;

  float d = chassis.frontSensor.objectDistance(distanceUnits::in);
  chassis.drive(d- GOAL_WALL_DISTANCE-2, h, 2);
  chassis.stop(hold);
  scoreUntilDone(true, 1200);  // 7 balls

  // get matchloads
  intake();
  chassis.drive(20, h-3, 2); // tune the angle to better align with the matchloads
  chassis.targetHeading = h;
  getMatchloads();
  chassis.drive(9-GOAL_WALL_DISTANCE, h, 2); 
  scoreUntilDone(false); 
}

// ----------------------------------------------------------------------------
//                Skill auton
// ----------------------------------------------------------------------------


void fourMatchloads()
{
  teamColor = 0;
  setWing(false);

  // get right side matchloads
  chassis.setHeading(-90);

  chassis.drive(-SIDEWALL_DISTANCE,  -90, 2, true);
  setMatchload();
  intake();
  chassis.turn(180, 10, 5); 
  getMatchloads();

  // go to left side
  setMatchload(false);
  chassis.drive(-72, 10, 90, 7, 10);
  chassis.drive(-SIDEWALL_DISTANCE, 90, 2, true);

  // score
  chassis.turn(180, 12, 2);
  scoreMatchloads();

  // 14.5 seconds

    // go to the other side
  chassis.drive(13, 180, 10);
  chassis.turn(90, 12, 10);
  chassis.drive(14, 90, 10);
  chassis.turn(180, 12, 10);
  chassis.drive(-80, 180, 10);
  // 3.5 seconds

  chassis.turn(90, 12, 10);
  chassis.drive(-SIDEWALL_DISTANCE,  90, 2, true);
  setMatchload();
  intake();
  chassis.turn(0, 10, 5); 
  getMatchloads();

  setMatchload(false);
  chassis.drive(-72, 10, -90, 7, 10);
  chassis.drive(-SIDEWALL_DISTANCE, -90, 2, true);

  // score
  chassis.turn(0, 12, 2);
  scoreMatchloads();
}


void skillDrive()
{
  fourMatchloads();
  // drive (or auto): clear opponent parking zone
  // drive: score a few balls in the middle goal
  // drive: park
}

void skillAuton()
{
  fourMatchloads();
  // score a few balls in the middle
  chassis.drive(12, 0, 1);  // tune the distance to align with middle goal
  chassis.turn(-90);
  intake();
  chassis.drive(19, -135, 1);
  chassis.drive(18, 3);
  chassis.turn(45);
  intake(0);
  chassis.drive(-7);
  score(6);
  wait(1800, msec);
  intake(0);
  // 7.5 sec

  chassis.drive(15);
  chassis.turn(180);
  intake();
  chassis.drive(30, 180, 10);
  chassis.drive(46, 3, 180, 6, 1, true);
  chassis.turn(-45);
  chassis.drive(8);
  intake(-10);
  wait(1500, msec);
  intake(0);
  // 6.3 seconds
}
// ----------------------------------------------------------------------------
//             autons functions
// ----------------------------------------------------------------------------

// Runs the selected autonomous routine.
void runAutonItem() {
  additionalSetupAuton();
  skillAuton();
}

// The names of the autonomous routines to be displayed in the menu.
char const * autonMenuText[] = {
  "skill"
};




// ----------------------------------------------------------------------------
//                 Menu display
// ----------------------------------------------------------------------------
int autonNum;                         // Total number of autons, automatically calculated based on the size of the autonMenuText array
bool autonTestMode = false;           // Indicates if in test mode
bool autonStarted = false;           // Flag to exit the autonomous menu
bool endGameTimerEnabled = false;      // Flag to indicate if endgame timer is enabled 
const int END_GAME_SECONDS = 85;      // Endgame reminder starts at 85 seconds

int teamColor = 0; // 0: not set, 1: red, 2: blue

// The function is called when the autonomous period starts.
void autonomous(void) {
  // Exits the autonomous menu.
  autonStarted = true;
  endGameTimerEnabled = true;
  // Runs the selected autonomous routine.
  runAutonItem();
}

// This function prints the selected autonomous routine to the brain and controller screens.
void printMenuItem() {
  // Clears the brain screen.
  if (teamColor == 1) 
  {
    Brain.Screen.clearScreen(color::red);
  }
  else if (teamColor == 2) 
  {
    Brain.Screen.clearScreen(color::blue);
  }
  else
  {
    Brain.Screen.clearScreen(color::black);
  }
  // Sets the cursor to the second row, second column.
  Brain.Screen.setCursor(2, 2);
  currentAutonSelection = currentAutonSelection % autonNum;

  // Prints the selected autonomous routine name.
  Brain.Screen.print("%s", autonMenuText[currentAutonSelection]);
  printControllerScreen(autonMenuText[currentAutonSelection]);
}

// This function displays the autonomous menu on the brain screen.
void showAutonMenu() {
  autonNum = sizeof(autonMenuText) / sizeof(autonMenuText[0]);

  Brain.Screen.setFont(mono40);
  printMenuItem();

  // This loop runs until the autonomous menu is exited.
  while (!autonStarted) {
    if (Brain.Screen.pressing()) {
      // Waits until the finger is lifted up from the screen.
      while (Brain.Screen.pressing()) {
        wait(20, msec);
      }

      if (Brain.Screen.yPosition() < 120)
      {
        // Cycles through the autonomous routines.
        currentAutonSelection = (currentAutonSelection + 1) % autonNum;
        controller1.rumble(".");
      }
      printMenuItem();
    }
    // This wait prevents the loop from using too much CPU time.
    wait(50, msec);
  }
  Brain.Screen.setFont(mono20);
}

// This function is a thread that runs in the background to remind the driver of the end game.
void endgameTimer() {
  // Waits until the end game starts.
  while (Brain.Timer.time(sec) < END_GAME_SECONDS) {
    wait(500, msec);
  }
  if (endGameTimerEnabled)
  {
    printControllerScreen("end game");
    controller1.rumble("-");
  }

  // Checks the motors health every 60 seconds in drive practice
  while(true)
  {
    wait(60, seconds);
    if (!autonTestMode) checkMotors(NUMBER_OF_MOTORS);
  }
}

void exitAuton()
{
  autonStarted = true;
    // Clears the brain timer.
  Brain.Timer.clear();
    // Starts the end game timer thread.
  thread endgameTimer_thread = thread(endgameTimer);
}

bool setupinertialSensor() {
  wait(100, msec);
  if (!chassis.inertialSensor.installed()) {
    printControllerScreen("inertial failure");
    controller1.rumble("---");
    wait(2, seconds);
    return false;  
  }

  chassis.inertialSensor.calibrate(3);
  // Waits until the inertial sensor is calibrated.
  while (chassis.inertialSensor.isCalibrating()) {
    wait(100, msec);
  }
  // Rumbles the controller to indicate that the inertialSensor is calibrated.
  printControllerScreen("gyro calibrated");
  controller1.rumble(".");
  return true;
}

void setupTeamColor(){

}

void loadConfigParameters()
{
  // load parameters from the SD card
  if (Brain.SDcard.isInserted()) {
    if (Brain.SDcard.exists("parameters.txt")) {  
      // open the file for reading
      uint8_t  myReadBuffer[1000];  
      Brain.SDcard.loadfile("parameters.txt", myReadBuffer, sizeof(myReadBuffer));
      wait(0.5, seconds);

      char line_buffer[256];
      char* buffer_ptr = (char*)myReadBuffer;
      char* line_end;

      // Process the buffer line by line
      while ((line_end = strchr(buffer_ptr, '\n')) != NULL) {
          // Copy the current line into the line_buffer
          int line_len = line_end - buffer_ptr;
          strncpy(line_buffer, buffer_ptr, line_len);
          line_buffer[line_len] = '\0';

          // Find the position of the '=' character
          char* equals_sign = strchr(line_buffer, '=');
          if (equals_sign != NULL) {
              // Null-terminate the key part of the string
              *equals_sign = '\0';
              
              // Extract the key and value strings
              char* key = trim_whitespace(line_buffer);
              char* value_str = trim_whitespace(equals_sign + 1);

              // Check if the line is for 'auton' and 'drive_mode'
              if (strcmp(key, "auton") == 0) {
                  currentAutonSelection = atoi(value_str);
              } else if (strcmp(key, "drive_mode") == 0) {
                  drive_mode = atoi(value_str);
              }
              else if (strcmp(key, "color_sort") == 0) {
                  teamColor = atoi(value_str);
                  if(teamColor!=0) printControllerScreen(teamColor==1?"team red":"team blue");
                  wait(0.5, seconds);
              }
          }
          
          // Move the pointer to the start of the next line
          buffer_ptr = line_end + 1;
      }
    }
  }
}

void saveConfigParameters()
{
  // save parameters to the SD card
  if (Brain.SDcard.isInserted()) {    
    // Create the parameter string with current values
    char parameter_buffer[256];
    sprintf(parameter_buffer, "auton = %d\ndrive_mode = %d\ncolor_sort = %d\n", currentAutonSelection, drive_mode, teamColor);
    
    // Save the parameters to the SD card
    int32_t result = Brain.SDcard.savefile("parameters.txt", (uint8_t*)parameter_buffer, strlen(parameter_buffer));
    
    if (result < 0) {
      printControllerScreen("save failed");
    }
    wait(0.5, seconds);
  } 
}

// This function is called before the autonomous period starts.
void pre_auton() {
  // Sets up the inertialSensor.
  bool inertialSensorSetupSuccess = setupinertialSensor();
  // Sets up the team color.
  setupTeamColor();

  bool motorsSetupSuccess = true;
  // Checks the motors.
  motorsSetupSuccess = checkMotors(NUMBER_OF_MOTORS);
  //set the parameters for the chassis
  setChassisDefaults();

  // load parameters from the SD card
 // if (currentAutonSelection!=-1) loadConfigParameters();
  // Shows the autonomous menu.
  if(inertialSensorSetupSuccess && motorsSetupSuccess) 
  {
    showAutonMenu();
    registerAutonTestButtons();
  }
}


// ----------------------------------------------------------------------------
//                 For testing autonomous and configuration
// ----------------------------------------------------------------------------


void autonTestButtonCheck()
{
    // within 5 seconds of driver control.
  while (Brain.Timer.time(sec) < 5 && !autonTestMode) {
    if (controller1.ButtonA.pressing())
    {
      wait(500, msec);
      if (controller1.ButtonA.pressing())
      {
        controller1.rumble("-");
        printControllerScreen("Test mode: ON");
        waitUntil(!controller1.ButtonA.pressing());
        showAutonMenu();
        autonTestMode = true;
        wait(1, seconds);
        break;
      }
    }
    wait(50, msec);
  }
  while(true)
  {
    if (autonTestMode) 
    {
      if(controller1.ButtonY.pressing())
      {
        waitUntil(!controller1.ButtonY.pressing());
       // changeTeamColor();
        saveConfigParameters();
        wait(0.5, sec);
        showAutonMenu();
      }
      if(controller1.ButtonX.pressing())
      {
        waitUntil(!controller1.ButtonX.pressing());
        changeDriveMode();
        saveConfigParameters();
      }
      if(controller1.ButtonRight.pressing())
      {
        waitUntil(!controller1.ButtonRight.pressing());
        controller1.rumble(".");
        //scroll through the auton menu
        currentAutonSelection = (currentAutonSelection + 1) % autonNum;
        saveConfigParameters();
        showAutonMenu();
      }
      if(controller1.ButtonA.pressing() && drive_mode != -1)
      {
        waitUntil(!controller1.ButtonA.pressing());
        //run the selected autonomous routine for testing and displays the run time.
        controller(primary).rumble(".");
        double t1 = Brain.Timer.time(sec);
        runAutonItem(); 
        double t2 = Brain.Timer.time(sec);
        char timeMsg[30];
        sprintf(timeMsg, "run time: %.1f", t2-t1);
        printControllerScreen(timeMsg);
        chassis.stop(coast);
      }
    } 
    wait(100, msec);
  }
}

// check the controller button press for autonomous testing.
void registerAutonTestButtons()
{
  if (!endGameTimerEnabled)
  {
    thread autonTestButtonThread = thread(autonTestButtonCheck);
  }
}


