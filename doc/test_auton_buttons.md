# Test Auton Button System

## Overview

The test auton system allows you to test autonomous routines during driver control with step-by-step execution capability. It uses multiple buttons for navigation and execution control.

## Complete Flow of Actions

###  Entering Test Mode
**Button: A** (hold within first 5 seconds of program startup)

```cpp
    controller1.rumble("-");
    printControllerScreen("Test mode: ON");
    waitUntil(!controller1.ButtonA.pressing());
    showAutonMenu();
    autonTestMode = true;
```

**What happens:**
- ✅ Controller rumbles with "-" pattern
- ✅ Displays "Test Mode: ON" on controller screen
- ✅ Shows auton menu
- ✅ Sets `autonTestMode = true`

---

###  Navigating the Auton Menu
**Button: Right** (when already in test mode)

```cpp
if (autonTestMode) {
  controller1.rumble(".");
  // if in test mode, scroll through the auton menu
  currentAutonSelection = (currentAutonSelection + 1) % autonNum;
  showAutonMenu();
}
```

**What happens:**
- ✅ Increments `currentAutonSelection` (cycles through available autons)
- ✅ Calls `showAutonMenu()` which displays menu on brain and controller screens
- ✅ Shows current selection (e.g., "auton1", "auton2", "auton_skill")

**Navigation Options:**
- **Right Button**: Move forward in menu (auton1 → auton2 → auton_skill → auton1...)

---


###  Running the Selected Auton/Step
**Button: A** (when in test mode)

```cpp
void buttonAAction()
{
  if (autonTestMode) 
  {
    // If in test mode, run the selected autonomous routine for testing and displays the run time.
    controller(primary).rumble(".");
    double t1 = Brain.Timer.time(sec);
    runAutonItem(); 
    double t2 = Brain.Timer.time(sec);
    char timeMsg[30];
    sprintf(timeMsg, "run time: %.0f", t2-t1);
    printControllerScreen(timeMsg);
    chassis.stop(coast);
  }
}
```

**What happens:**
- ✅ Checks if in test mode
- ✅ Records start time
- ✅ Calls `runAutonItem()` which executes the selected auton
- ✅ Calculates and displays run time
- ✅ Stops chassis with coast
- ✅ Controller rumbles to confirm execution

---

###  Abort auto driving
- ✅ At any time, move joystick to abort the auto driving.

---

###  Quick test code
- ✅ When not in auton test mode, press and hold 'A' button to execute the quick test code at the end of 'auton.cpp'
```cpp
void quickTestCode()
{
   // disable button if in auton test mode, config mode, or in compeitition mode
  if (autonTestMode  || endGameTimerEnabled) return; 
  wait(300, msec);
  if (controller1.ButtonA.pressing()) return; //only trigger single press

  double t1 = Brain.Timer.time(sec);
  printControllerScreen("Running test...");
  //write code here:

  double t2 = Brain.Timer.time(sec);
  char timeMsg[30];
  sprintf(timeMsg, "run time: %.1f", t2-t1);
  printControllerScreen(timeMsg);
 intake(0);
  chassis.stop(hold);
  wait(500, msec);
  chassis.stop(coast); 
}

```
---

### Menu System
The menu system automatically calculates the number of available autons based on the `autonMenuText` array in `autons.cpp`:

```cpp
char const * autonMenuText[] = {
    "auton1",
    "auton2", 
    "auton_skill"
};
```

