#include "./subsystems/claw.h"
#include "main.h"
#include "devices.h"
#include "globals.h"
#include "pros/device.hpp"
#include "pros/rtos.hpp"

namespace Claw{
  int claw_state = OFF;
  bool detect = false;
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
      // set motor velocity
      claw_motor.move_velocity(150);
      pros::delay(1000);
      claw_motor.move_velocity(0);
    } else if (state == REV){
      claw_state = REV;
      // set motor velocity
      claw_motor.move_velocity(-150);
    } else{
      claw_state = OFF;
      // set motor velocity
      claw_motor.move_velocity(0);
    }
  }
  int get(){
    return claw_state;
  }
  void update(){
    // pros::delay(10);
    // while(detect){
    //   if(abs(claw_motor.get_actual_velocity())<=10){
    //     pros::delay(300);
    //     claw_motor.move_velocity(0);
    //     detect = false;
    //   }
    // }
  }
}

