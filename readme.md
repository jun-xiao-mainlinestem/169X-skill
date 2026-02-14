# RGB BOTS template
From Haverford Robotics Team 169 (The Cavalry) and RGB Bots Team 99009A (the little red pony).

This project provides a lightweight C++ template for VEX V5 robotics. It offers a modular architecture and a simple library for PID driving control and autonomous code structure, allowing teams to quickly get their robot operational and adapt the core functionality to their needs. The built-in test mode allows teams to step through and test all of their autonomous routines during driver control, providing a unique way to debug and iterate without having to rebuild multiple programs or require the field switch.

## Target Audience

This library is designed specifically for teams who are getting started with VEX V5 c++ programming and do **NOT** have odometry (tracking wheel) setups. Advanced high school teams often use comprehensive libraries like [JAR-Template](https://github.com/JacksonAreaRobotics/JAR-Template) and [LemLib](https://github.com/LemLib/LemLib) that provide features such as path following and pure pursuit. In contrast, this template focuses on simplicity and ease of use, allowing teams to quickly get their robot operational without the complexity of advanced positioning systems.

## Installation
*   **Prerequisites:** Before you begin, make sure:
    - You have [VSCode with VEX extension](https://kb.vex.com/hc/en-us/categories/360002333191-V5?sc=vs-code-extension) installed.
    - (Optional) You have the [GitHub](https://github.com/) account and extension in VS Code installed.
    - (Optional) If you are using Mac with Apple silicon: [install Rosetta](https://support.apple.com/en-us/102527) to simulate Intel chip if errors show up with VEX extension.
*   **Download and Open the Project:** 
    *   Download [the source code as a ZIP file](). Unzip and extract the downloaded files to a local folder.
    *   In VSCode, go to `File > Open Folder` and select the extracted folder.
    *  (Optional) Or follow the instructions to [pull the repository](doc/how_to_clone_and_pull_with_vscode.md) from github using VSCode.
*   **(Optional) If the project cannot build correctly**: 
    *   [Create a new v5 project](https://kb.vex.com/hc/en-us/articles/20146074601748-Creating-VS-Code-Projects-for-V5#:~:text=Select%20the%20'New%20Project'%20button,and%20select%20the%20corresponding%20icon.). Copy the dowloaded `src` and the `include` folders to the new project.

## Project Structure

The project is organized into the following directories:

*   `src/`: Main source code
    *   `main.cpp`: Entry point of the program
    *   `robot-config.cpp`: Configuration for drivetrain and other subsystems with helper functions
    *   `autons.cpp`: Autonomous routines
    *   `rgb-template/`: Library code
*   `include/`: Header files
*   `doc/`: Additional documentation


## Configuration

For detailed step-by-step configuration instructions, see [Configuration Guide](doc/configuration_guide.md).

### (Optional) Button Controls ([robot-config.cpp](src/robot-config.cpp))

*   **Button Functions:** In the 'Button controls' section, complete the button functions for the buttons that are used.

## Test Sample Program
- **Build Project and Run Program:**
  - Download the program to the brain and use game controller to select the program slot and run the program.
- **Drive Mode:**
  - Double Arcade Drive (default): Use left stick to turn and right stick to drive forward/backward
  - Single Arcade Drive: Use right stick to turn and drive forward/backward
  - Tank Drive: Use left stick for left side motors, right stick for right side motors  
  - Change drive mode for different drivers: Enter the test mode within 5 seconds of program startup and press the controller's `X button` to switch modes. Or set the `drive_mode` variable in the program directly.
- **Automatic Motor Health and Game Time Monitoring**: 
  - The controller will vibrate and display warning messages if any motors are disconnected or overheated (temperature limit: 50°C). Check motor connections and temperatures immediately when alerts occur.
  - The controller will vibrate and display the "end game" message near end game.

## Autonomous Routines ([autons.cpp](src/autons.cpp))

-   **Auton Functions:** Write your autonomous routines as separate functions.
-   **Auton Mappings:** Map auton functions to auton menu items in the `runAutonItem()` function 
-   **Auton Menu Text:** Add the names of your autonomous functions to the `autonMenuText` array to make them shown on the brain's and controller's screen.
- **(Optional) Test all autons during driver control**:
    - Hold the controller's `A button` within 5 seconds of program startup to enter test mode.
    - When in test mode, press the `A button` to run the selected auton or current step.
    - When in test mode, press the `Right buttons` to cycle through the list of autonomous routines and press the `Down buttons` to navigate through individual steps of the current auton.
    - When in test mode, press the `Left button` to toggle Team Color (Red/Blue).
    - At any time, to abort the auton driving, simply move the joystick.


## Programming Interfaces of the library

### Drive APIs ([drivetrain.h](include/rgb-template/drivetrain.h))
The `Drive` class provides a set of APIs to control the robot's movement using voltage.

### `driveWithVoltage(float leftVoltage, float rightVoltage)`
This is the most basic drive function. It sets the voltage for the left and right sides of the drivetrain directly. 

**Example:**

```cpp
// Drive forward at half speed for 1 second
chassis.driveWithVoltage(6, 6);
wait(1000, msec);
// rotate slowly for 1 second
chassis.driveWithVoltage(-4, 4);
wait(1000, msec);
chassis.stop(coast);
```

### `turn(...)`

This API turns the robot to a specific heading using a PID controller.

**Variations:**

1.  `turn(float heading)`: Turns to the specified heading with default parameters.
2.  `turn(float heading, float turnMaxVoltage)`: Limits the maximum voltage for a slower, more accurate turn.

**Examples:**

```cpp
// Simple turn to 90 degrees
chassis.turn(90);

// Slower, more accurate turn
chassis.turn(-90, 6);
```

### `drive(...)`

This API drives the robot a specific distance using a PID controller, with options for maintaining a heading.

**Variations:**

1.  `drive(float distance)`: Drives the specified distance with default parameters.
2.  `drive(float distance, float driveMaxVoltage)`: Limits the maximum voltage for driving.
3.  `drive(float distance, float driveMaxVoltage, float heading, float headingMaxVoltage)`: Drives while turning a specific heading (curved drive). **For consistent result, choose a lower headingMaxVoltage less than 6V.**

**Examples:**

```cpp
// Drive forward 24 inches
chassis.drive(24);

// Drive backward 24 inches with a maximum voltage of 8
chassis.drive(-24, 8);

// Drive forward 24 inches while turning to a heading of 45 degrees
chassis.drive(24, 10, 45, 4);
```

### `setHeading(...)`

This API set the robot to a specific heading, e.g. when the auton routine starts.

**Examples:**

```cpp
// set robot intial heading to 90 degrees
chassis.setHeading(90);

```
### Advanced Driving
- motion chaining using early exit
- distance sensing using distance sensors








