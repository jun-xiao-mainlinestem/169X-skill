using namespace vex;

#define comp_robot

#ifdef comp_robot
const int INERTIAL_SCALE = 359;
const int NUMBER_OF_MOTORS = 9;
#define LEFT_PORT1 PORT4
#define LEFT_PORT2 PORT5
#define LEFT_PORT3 PORT6
#define RIGHT_PORT1 PORT1
#define RIGHT_PORT2 PORT2
#define RIGHT_PORT3 PORT3
#define INERTIAL_PORT PORT8
#define FRONT_DISTANCE_PORT PORT10
#define BACK_DISTANCE_PORT PORT11
#define SCORE_OPTICAL_PORT PORT14
#endif

#ifdef practice_robot
float const INERTIAL_SCALE = 359;
#define LEFT_PORT1 PORT4
#define LEFT_PORT2 PORT5
#define LEFT_PORT3 PORT6
#define RIGHT_PORT1 PORT1
#define RIGHT_PORT2 PORT2
#define RIGHT_PORT3 PORT3
#define INERTIAL_PORT PORT8
#define FRONT_DISTANCE_PORT PORT10
#define BACK_DISTANCE_PORT PORT11
#endif

void intake(int voltage = 12);
void score(int voltage = 12);
bool matchColor(optical sensor);

void setWing(bool descore = true);

extern bool matchLoadUp;
void setMatchload(bool down = true);

void additionalSetupDriver();
void additionalSetupAuton();
void setChassisDefaults();
void quickTestCode();

extern bool driverControlStarted;

// ------------------------------------------------------------------------
//              Standard setup
// ------------------------------------------------------------------------

// A global instance of the brain used for printing to the V5 Brain screen.
extern brain Brain;
extern controller controller1;
// Forward declaration of the Drive class.
class Drivetrain;
// A global instance of the Drive class.
extern Drivetrain chassis;
extern int drive_mode;
extern optical scoreOptical;
extern optical matchloadOptical;

void changeDriveMode();
void usercontrol();

void setupButtonMapping();
void buttonL1Action();
void buttonL2Action();
void buttonR1Action();
void buttonR2Action();
void buttonLeftAction();
void buttonRightAction();
void buttonUpAction();
void buttonDownAction();
void buttonAAction();
void buttonBAction();
void buttonXAction();
void buttonYAction();

