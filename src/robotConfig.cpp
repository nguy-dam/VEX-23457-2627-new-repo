#include "robotConfig.hpp"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motor_group.hpp"
#include "pros/optical.hpp"
#include <string>

pros::MotorGroup cascade({19, -20, -2}, pros::v5::MotorGears::blue,
                         pros::v5::MotorUnits::rotations);
pros::MotorGroup hand({4,-3}, pros::v5::MotorGears::green, pros::v5::MotorUnits::rotations);
pros::Motor handOnce(4, pros::v5::MotorGears::green, pros::v5::MotorUnits::rotations);

pros::Motor outintake(-1, pros::v5::MotorGears::green, pros::v5::MotorUnits::rotations);
                    
pros::adi::Pneumatics clamp('A', false); // REMOVE THIS LINE ENTIRELY From robotAuto.cpp!

pros::Optical optical(8);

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

void flipper(std::string color)
{
  double idx1;
  double idx2;
  if (color == "red")
  {
    idx1 = 24; idx2 = 359;
    if(10 >= optical.get_hue() || optical.get_hue() >= 350)
    {
      hand.move_voltage(0);
    }
    else
    {
      hand.move_voltage(-12000);
    }
  }
  else if (color == "blue")
  {
    idx1 = 203; idx2 = 251;
    if(idx1 <= optical.get_hue() && optical.get_hue() <= idx2)
    {
      hand.move_voltage(0);
    }
    else
    {
      hand.move_voltage(-12000);
    }
  }
  else return;
}

void flipStop()
{
  hand.move_voltage(0);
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