#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/llemu.hpp"
#include "liblvgl/llemu.hpp "
#include "globals.h"
#include "auton.h"
namespace Robot{
namespace Globals{

pros::Controller controller(pros::E_CONTROLLER_MASTER);
pros::MotorGroup left_mg({20, -8});    // Creates a motor group with forwards ports 1 & 3 and reversed port 2
pros::MotorGroup right_mg({9, -19});  // Creates a motor group with forwards port 5 and reversed ports 4 & 6

pros::Motor left_arm(-1, pros::MotorGearset::red);
pros::Motor right_arm(3, pros::MotorGearset::red);

pros::adi::Pneumatics flip('B', false);
pros::adi::Pneumatics claw('A',false);

lemlib::Drivetrain drivetrain(&left_mg, // left motor group
	&right_mg, // right motor group
	13, // 10 inch track width
	lemlib::Omniwheel::NEW_325, // using new 4" omnis
	360, // drivetrain rpm is 360
		2 // horizontal drift is 2 (for now)
);
pros::Imu imu(5);
pros::Rotation rotation_sensor(-16);
lemlib::TrackingWheel vertical_tracking_wheel(&rotation_sensor, lemlib::Omniwheel::NEW_325, -2.5);

lemlib::OdomSensors sensors(nullptr, // vertical tracking wheel 1, set to null
	nullptr, // vertical tracking wheel 2, set to nullptr as we are using IMEs
	nullptr, // horizontal tracking wheel 1
	nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
	&imu // inertial sensor
);

// lateral PID controller
lemlib::ControllerSettings lateral_controller(10, // proportional gain (kP)
											0, // integral gain (kI)
											40, // derivative gain (kD)
											0, // anti windup
											0, // small error range, in inches
											00, // small error range timeout, in milliseconds
											0, // large error range, in inches
											00, // large error range timeout, in milliseconds
											0 // maximum acceleration (slew)
);

// angular PID controller
lemlib::ControllerSettings angular_controller(2, // proportional gain (kP)
											0, // integral gain (kI)
											20, // derivative gain (kD)
											0, // anti windup
											0, // small error range, in degrees
											00, // small error range timeout, in milliseconds
											0, // large error range, in degrees
											00, // large error range timeout, in milliseconds
											0 // maximum acceleration (slew)
);

	// input curve for throttle input during driver control
lemlib::ExpoDriveCurve throttle_curve(3, // joystick deadband out of 127
									10, // minimum output where drivetrain will move out of 127
									1.019 // expo curve gain
);

// input curve for steer input during driver control
lemlib::ExpoDriveCurve steer_curve(3, // joystick deadband out of 127
								10, // minimum output where drivetrain will move out of 127
								1.019 // expo curve gain
);

// create the chassis
lemlib::Chassis chassis(drivetrain,
						lateral_controller,
						angular_controller,
						sensors,
						&throttle_curve, 
						&steer_curve
);
}
}