#include "./subsystems/claw.h"
#include "main.h"
#include "devices.h"
#include "globals.h"
#include "pros/device.hpp"
#include "pros/rtos.hpp"
#include "./subsystems/lift.h"

namespace Claw{
  int claw_state = OFF;
  bool detect = false;
  bool away = false;
  int store;
  // toggle claw 
  void toggle(){
    //reverse current state 
    if(claw_state == FWD){
      set(OFF);
    }else{
      set(FWD);
    }
  }
  // set claw state; called by above function
  void set(int state){
    //claw_motor.set_brake_mode(pros::motor_brake_mode_e_t::E_MOTOR_BRAKE_COAST);
    if(state == FWD){
      claw_state = FWD;
      claw_motor.move_velocity(150);
    } else if (state == REV){
      claw_state = REV;
      claw_motor.move_velocity(-150);
    } else{
      claw_state = OFF;
      claw_motor.move_velocity(0);
    }
  }
  int get(){
    return claw_state;
  }
  void update(){
    if(distance.get() < 45 && claw_state == FWD){ // example threshold value
      set(OFF);
      Lift::slight_up();
      // claw is now holding an object - this code errors
      away = true;
    }
    else if (away && distance.get() > 1000 && claw_state == REV)
    {
      away = false;
      set(OFF);
    }
  }
}

