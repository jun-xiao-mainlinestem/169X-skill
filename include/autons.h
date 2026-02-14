#pragma once
#include "rgb-template/drivetrain.h"

float const SIDEWALL_DISTANCE = 20;
float const SIDEWALL_DISTANCE_FRONT = 20;
float const GOAL_WALL_DISTANCE = 38.7;


void driveToMatchload(int side, bool backward = true);
void getMatchloads();
void fourMatchloads();
void skillAuton();

// ------------------------------------------------------------------------
//               standard auton functions and variables
// ------------------------------------------------------------------------
void pre_auton();
void autonomous();
void exitAuton();

void registerAutonTestButtons();

extern int currentAutonSelection;
extern bool autonTestMode;
extern bool endGameTimerEnabled;

extern int teamColor;


