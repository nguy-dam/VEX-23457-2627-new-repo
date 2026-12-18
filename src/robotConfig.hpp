#pragma once
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motor_group.hpp"
#include "pros/optical.hpp"
#include "pros/adi.hpp"

extern pros::Optical optical;
extern pros::MotorGroup cascade;
extern pros::MotorGroup hand;
extern pros::adi::Pneumatics clamp;

void setBrakeModes();

//Manual functions
void cascadeUp();
void cascadeDown();
void cascadeStop();
void ToggleClampOn();
void flipper(std::string color);
void flipStop();
// auto functions
void cascadeWaitUp(int tim);
void cascadeWaitDown(int tim);
