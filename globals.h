namespace Robot{
namespace Globals{
extern pros::Controller controller;
extern pros::MotorGroup left_mg;
extern pros::MotorGroup right_mg;
extern lemlib::Drivetrain drivetrain;
extern lemlib::ControllerSettings lateral_controller;
extern lemlib::ControllerSettings angular_controller;
extern lemlib::ExpoDriveCurve steer_curve;
extern lemlib::ExpoDriveCurve throttle_curve;
extern lemlib::Chassis chassis;
extern pros::Motor left_arm;
extern pros::Motor right_arm;
extern pros::adi::Pneumatics flip;
extern pros::adi::Pneumatics claw;
}
}