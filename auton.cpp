#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/llemu.hpp"
#include "liblvgl/llemu.hpp "
#include "globals.h"
#include "auton.h"
#include "pros/motors.h"

using namespace Robot;
using namespace Robot::Globals;

void Robot::Autonomous::subway() {
    chassis.setPose(-64,-3,0);
	chassis.moveToPoint(-64,53,1500);
	chassis.turnToPoint(8,40,1000);
	chassis.moveToPoint(8,40,1500);
	chassis.waitUntilDone();
	chassis.turnToPoint(8,66,1000);
	chassis.moveToPoint(8,66,1000);
}