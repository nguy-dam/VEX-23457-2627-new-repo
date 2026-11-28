#include "robotConfig.hpp"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motor_group.hpp"

pros::MotorGroup cascade({19, -20}, pros::v5::MotorGears::blue,
                         pros::v5::MotorUnits::rotations);
pros::MotorGroup hand({4, -3}, pros::v5::MotorGears::green,
                    pros::v5::MotorUnits::rotations);

pros::MotorGroup hand1({4, -3}, pros::v5::MotorGears::green,
                    pros::v5::MotorUnits::rotations);
                         
pros::adi::Pneumatics clamp('A', false); // REMOVE THIS LINE ENTIRELY From robotAuto.cpp!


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

void flipMan()
{
  hand1.move_voltage(-12000);
}

void flipManStop()
{
  hand1.move_voltage(0);
}

