#include "./subsystems/lift.h"
#include "main.h"
#include "devices.h"
#include "globals.h"
#include "./subsystems/func.h"
namespace Lift{
  // cascade max height: 12500
  int lift_state = OFF;
  int pos = 90;

  void toggle(){
    if (lift_state == OFF){
      set(EXT);
    } else {
      set(OFF);
    }
  }
  void set(int state){
    lift_state = state;
    if (state == OFF){
      // goes down
      lift_motor.move_velocity(200);
      lift_motor_2.move_velocity(200);
    } else if (state == EXT){
      // goes up
      lift_motor.move_velocity(-200);
      lift_motor_2.move_velocity(-200);
    } else if (state == HOLD){
      lift_motor_2.brake();
      lift_motor.brake();
    }
  }
  int get(){
    return lift_state;
  }
  void slight_up(){
    lift_motor.move_velocity(-50);
    lift_motor_2.move_velocity(-50);
    pros::delay(100); // slight delay to allow the motors to move slightly up
    lift_motor.move_velocity(0);
    lift_motor_2.move_velocity(0);
  }
}
// lift_motor.tare_position();
// if (lift_state){
//       // goes down
//       lift_motor.move_absolute(-pos, 100);  
//       // optional - stalls program until lift completes execution
//       while (!((lift_motor.get_position() < -pos - 5) && (lift_motor.get_position() > -pos + 5))) {
//         pros::delay(2);
//     }