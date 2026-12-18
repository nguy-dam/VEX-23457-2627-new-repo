#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/abstract_motor.hpp"
#include "pros/imu.hpp"
#include "pros/misc.h"
#include "pros/motor_group.hpp"
#include "robotConfig.hpp"

/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}

std::string teamColor = "red"; // default to red, change in autonomous() if needed

pros::MotorGroup leftMg({13,14}, pros::v5::MotorGear::blue);
pros::MotorGroup rightMg({-11,-12}, pros::v5::MotorGear::blue);

// drivetrain settings
lemlib::Drivetrain drivetrain(&leftMg, // left motor group
                              &rightMg, // right motor group
                              10.2, // 10 inch track width
                              lemlib::Omniwheel::NEW_325, // using new 4" omnis
                              360, // drivetrain rpm is 360
                              8
);

pros::IMU imu(21);
pros::Rotation horRot(15); //Related to line 52, fixing required

//pros::Rotation verRot(13); 

lemlib::TrackingWheel horTracking(&horRot, lemlib::Omniwheel::NEW_2, -2.76);
//lemlib::TrackingWheel verTracking(&verRot, lemlib::Omniwheel::NEW_325, -1);

lemlib::OdomSensors sensors(nullptr,      // vertical tracking wheel 1 (none, uses drive motors)
                            nullptr,      // vertical tracking wheel 2
                            &horTracking, // horizontal tracking wheel 1
                            nullptr,      // horizontal tracking wheel 2
                            &imu          // inertial sensor
);

//PID
lemlib::ControllerSettings linearController(12,  // proportional gain (kP)
                                            0,   // integral gain (kI)
                                            35,   // derivative gain (kD)
                                            0,   // anti windup
                                            0.5,   // small error range, in inches
                                            0, // small error range timeout, in milliseconds
                                            0,   // large error range, in inches
                                            0, // large error range timeout, in milliseconds
                                            0   // maximum acceleration (slew)
);

lemlib::ControllerSettings angularController(10,   // proportional gain (kP)
                                             0,   // integral gain (kI)
                                             35,  // derivative gain (kD)
                                             0,   // anti windup
                                             0.5,   // small error range, in degrees
                                             0, // small error range timeout, in milliseconds
                                             0,   // large error range, in degrees
                                             0, // large error range timeout, in milliseconds
                                             0    // maximum acceleration (slew)
);

lemlib::ExpoDriveCurve
    steer_curve(3,    // joystick deadband out of 127
                10,   // minimum output where drivetrain will move out of 127
                1.017 // expo curve gain
    );

lemlib::ExpoDriveCurve
    throttle_curve(3,    // joystick deadband out of 127
                   10,   // minimum output where drivetrain will move out of 127
                   1.021 // expo curve gain - fix by driver
    );

lemlib::Chassis chassis(drivetrain, linearController, angularController, sensors, &throttle_curve, &steer_curve);

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
	pros::lcd::set_text(1, "Hello PROS User!");

	pros::lcd::register_btn1_cb(on_center_button);
	chassis.calibrate();
	setBrakeModes();
	optical.set_led_pwm(100);

	// print position to the brain screen in a separate task,
	// so initialize() can return and opcontrol/autonomous can start
	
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

ASSET(path_jerryio_txt); // The path jerry file path. Details in notebook

void autonomous() {
	leftMg.set_brake_mode_all(pros::v5::MotorBrake::brake);
	rightMg.set_brake_mode_all(pros::v5::MotorBrake::brake);

	// TUNING PID STAGE
	leftMg.set_brake_mode_all(pros::v5::MotorBrake::brake);
	rightMg.set_brake_mode_all(pros::v5::MotorBrake::brake);

	// TUNING PID STAGE
	
	chassis.setPose(0,62.5,180);

	flipper(teamColor);
	pros::delay(500);
	flipStop();

	cascadeWaitUp(500);

	//field near
	// chassis.setPose(0,62.5,180);
	// chassis.moveToPoint(0, 60, 2500);
	// chassis.turnToHeading(270, 1500);
	// chassis.moveToPoint(-18,60.5, 1000);
	// chassis.waitUntilDone();
	// cascadeWaitDown(100);
	// clamp.extend();
	// pros::delay(500);
	// chassis.moveToPoint(-8, 49, 2500, {.forwards = false});

	// field far
	chassis.moveToPoint(0,49, 1000);
	chassis.turnToPoint(17, 50, 1500);
	chassis.moveToPoint(18,49.5, 1000);
	chassis.waitUntilDone();
	cascadeWaitDown(100);
	clamp.extend();
	pros::delay(500);
	chassis.moveToPoint(8, 49, 2500, {.forwards = false});

	chassis.turnToPoint(26, 29, 2500);
	chassis.moveToPoint(26, 27, 2500, {.minSpeed = 30});
	chassis.waitUntilDone();
	clamp.retract();
	pros::delay(500);
	cascadeWaitUp(1000);
	chassis.moveToPoint(8, 50, 2500, {.forwards = false});
	chassis.turnToPoint(17,55, 2000);
	chassis.moveToPoint(17,49, 2500);
	cascadeWaitDown(500);
	clamp.retract();

	// chassis.moveToPoint(8, 47, 2500, {.forwards = false});
	// cascadeWaitDown(500);
	// chassis.moveToPoint(18.493, 58.262, 2500);
	// chassis.moveToPoint(28.651, 57.677, 2500);
	// clamp.extend();
	// chassis.waitUntilDone();
	// cascadeWaitUp(1500);
	// chassis.moveToPoint(30.558, 47, 2500);
	// cascadeWaitDown(500);
	// clamp.retract();

	// AFTER PID TUNE
	// chassis.follow(path_jerryio_txt, 15, 2000, true); //look ahead need tuning
	// khoi.vu18236@wellspringsaigon.edu.vn Google History 5:16PM 28/11/2026 for actions in between
	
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
pros::Controller master(pros::E_CONTROLLER_MASTER);

void opcontrol() {
    // chassis back to default (coast) for driver control.
    // Done here and not at the end of autonomous(), because the field kills the
    // autonomous task when time runs out, so code at its end might never run.
    leftMg.set_brake_mode_all(pros::v5::MotorBrake::coast);
    rightMg.set_brake_mode_all(pros::v5::MotorBrake::coast);

	pros::Task screenTask([&]() {
		while (true) {
			pros::lcd::print(7, "Color: %f", optical.get_hue());
			pros::lcd::print(3, "X: %f", chassis.getPose().x);
			pros::lcd::print(4, "Y: %f", chassis.getPose().y);
			pros::lcd::print(5, "Theta: %f", chassis.getPose().theta);
			pros::lcd::print(6, "HorRot: %d", horRot.get_position());
			pros::delay(20);
		}
	});

    // loop forever
    while (true) {
        // get left y and right x positions
        int leftY = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        // move the robot
        chassis.arcade(leftY, rightX);

		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1))
		{
			cascadeUp();
		} 
		else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2))
		{
			cascadeDown();
		} 
		else
		{
			cascade.move_voltage(0);
		}

		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1))
		{
			ToggleClampOn();
		}

		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			flipper(teamColor);
		}
		else
		{
			flipStop();
		}

        // delay to save resources
        pros::delay(25);
    }
}