#include "main.h"
#include "globals.h"
#include "initialize.h"
#include "lemlib/api.hpp"
#include "devices.h"
#include "autonomous.h"
#include "./subsystems/arm.h"
#include "./subsystems/intake.h"
#include "./subsystems/lift.h"
#include "./subsystems/matchloader.h"
#include "./subsystems/wing.h"
#include "./auton/movement.h"
#include "./auton/left_side.h"
#include "./auton/right_side.h"
#include "./auton/sawp.h"
#include "./auton/skills.h"
#include "./auton/threePin.h"
#include "./subsystems/claw.h"

void screen() {
	// loop forever
	while (true) {
		// if(chassis.isInMotion()){
			// get current position of bot and display on screen every 50ms; task 1
			lemlib::Pose pose = chassis.getPose();
			printf("X: %f, Y: %f, Theta: %f\n", pose.x, pose.y, pose.theta);
			pros::lcd::print(1, "X: %f, Y: %f, Theta: %f\n", pose.x, pose.y, pose.theta);
			pros::lcd::print(3, "Claw:%d",Claw::get());
			pros::lcd::print (5, "vel:%f",claw_motor.get_actual_velocity());
			int32_t dist_mm = distance.get(); 
			pros::lcd::print(7, "Distance: %d mm", dist_mm);
			//pros::lcd::print (7, "imotor:%d",intake_motor.get_position());
			pros::delay(100);
		}
	// }
}
void update_subsystems() {
	// check if bot is in autonomous phase
	// while(pros::competition::is_autonomous()){
	// 	Arm::arm_pid();
	// 	pros::delay(5);
	// 	Autonomous::moveToGoal(true);
	// }
}

// automatically run by PROS when comp switch sent to autonomous
void autonomous() {
    ai_sensor.reset();
	int route = get_routine();
  	ai_sensor.enable_detection_types(pros::AivisionModeType::colors);
  	ai_sensor.set_color(goal_colour);
	// start tasks; task 3
	pros::Task screen_task(screen);
	pros::Task subsystems_task(update_subsystems);
	// Autonomous::moveToGoal(true);

	if(route == LEFT_SIDE){
		left_side();
	}else if(route == LEFT_SIDE_MIDDLE){
		left_side_middle();
	}else if(route == SOLO_AWP){
		sawp();
	}else if(route == SKILLS){
		skills();
	}else if(route == NO_ROUTE){
	}else if(route == RIGHT_SIDE){
		right_side();
	} else if (route==THREE_PIN){
		threePin();
	}
}