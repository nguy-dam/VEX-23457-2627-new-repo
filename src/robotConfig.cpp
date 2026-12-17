#include "robotConfig.hpp"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motor_group.hpp"

pros::MotorGroup cascade({19, -20, -2}, pros::v5::MotorGears::blue,
                         pros::v5::MotorUnits::rotations);
pros::MotorGroup hand({4,-3}, pros::v5::MotorGears::green, pros::v5::MotorUnits::rotations);
pros::Motor handOnce(4, pros::v5::MotorGears::green, pros::v5::MotorUnits::rotations);

pros::Motor outintake(-1, pros::v5::MotorGears::green, pros::v5::MotorUnits::rotations);
                    
pros::adi::Pneumatics clamp('A', false); // REMOVE THIS LINE ENTIRELY From robotAuto.cpp!


// Brake modes must be set inside a function (C++ doesn't allow calls at file level).
// Called from initialize() in main.cpp.
void setBrakeModes() {
  cascade.set_brake_mode(pros::v5::MotorBrake::hold);
  hand.set_brake_mode(pros::v5::MotorBrake::brake);
}

//Manual functions
void cascadeUp() { cascade.move_voltage(12000); }

void cascadeDown() { cascade.move_voltage(-12000); }

void cascadeStop() { cascade.move_voltage(0); }


bool clampExtended = true;

void ToggleClampOn() {
  clampExtended = !clampExtended; // Flip the actual state tracking value

  if (clampExtended) {
    clamp.extend();
  } else {
    clamp.retract();
  }
}

void outintakeOn()
{
  outintake.move_voltage(12000);
}

void outintakeOff()
{
  outintake.move_voltage(0);
}

void flipMan()
{
  hand.move_voltage(-12000);
}

void flipManStop()
{
  hand.move_voltage(0);
}

void flipAuto()
{
  handOnce.move_relative(-360, 200);
}

// Auto functions
void cascadeWaitUp(int tim)
{
  cascade.move_voltage(12000);
  pros::delay(tim);
  cascade.move_voltage(0);
}

void cascadeWaitDown(int tim)
{
  cascade.move_voltage(-12000);
  pros::delay(tim);
  cascade.move_voltage(0);
}