#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/llemu.hpp"
#include "liblvgl/llemu.hpp "
#include "auton.h"
#include "globals.h"

using namespace Robot;
using namespace Robot::Globals;

/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
void on_center_button() {
	
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * 8to keep execution time for this mode under a few seconds.
 */



void initialize() {
    pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate(); // calibrate sensors
    // print position to brain screen
    pros::Task screen_task([&]() {
        while (true) {
            // print robot location to the brain screen
            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            // delay to save resources
			pros::lcd::register_btn0_cb(on_center_button);
            pros::delay(20);
        }
    });
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	Robot::Autonomous::subway();
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */



void opcontrol() {
    // loop forever
    bool isMoving = false;

    while (true) {
        // get left y and right y positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        // move the robot
        chassis.arcade(leftY, rightX);

        // delay to save resources
        pros::delay(25);


		if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_X)) {
			isMoving = true;
            left_arm.move_velocity(100);
			right_arm.move_velocity(100);
		} else if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)){
			isMoving = true;
            left_arm.move_velocity(-70);
			right_arm.move_velocity(-70);
		} else {
            if (isMoving) {
                left_arm.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
			    right_arm.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

			    left_arm.move_velocity(0);
			    right_arm.move_velocity(0);
            }
		}

        if(controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)){
            flip.toggle();
        }

        if(controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)){
            claw.toggle();
        }
        if(controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)){
            left_arm.move_absolute(725,100);
            right_arm.move_absolute(725, 100);
            isMoving = false;
        }

    }
}
