#include "main.h"
#include "lemlib/api.hpp"
#include "pros/abstract_motor.hpp"

/* ISSUES
p5
p7
*/
// defines ports, with negative value if reversed
#define INTAKE_MOTOR 99
#define ARM_MOTOR 99
#define LIFT_MOTOR 5 // 11W Motor
#define LIFT_MOTOR_2 -1 // 11W Motor - HAS WIRING ISSUE
#define BAR_MOTOR 99 // change later
#define CLAW_MOTOR 10

// define drivetrain motors - WHEN VIEWED FROM BEHIND
#define LEFT_FRONT_MOTOR - 12
#define LEFT_BACK_MOTOR  -11
#define LEFT_TOP_BACK_MOTOR  -13

#define RIGHT_FRONT_MOTOR  17
#define RIGHT_BACK_MOTOR 16
#define RIGHT_TOP_BACK_MOTOR 3

// pistons 'A' = 1
#define MATCHLOADER 99
#define WING 99
#define HOOD 99
#define DOUBLEPARK 99
//#define CLAW 'B'  // change later

// define sensors
#define INERTIAL 2
#define MATCHLOADER_SENSOR 99
#define HORIZONTAL_WHEEL 19
#define ARM_SENSOR 99
#define AI_SENSOR 99
#define VERTICAL_WHEEL 20
#define DISTANCE 8

//sensors: colour sensor, inertial sensor, auton selector?

pros::Controller master (pros::E_CONTROLLER_MASTER);

//motors

pros::MotorGroup left_motors ({LEFT_FRONT_MOTOR, LEFT_BACK_MOTOR, LEFT_TOP_BACK_MOTOR}, pros::MotorGear::blue);
pros::MotorGroup right_motors ({RIGHT_FRONT_MOTOR, RIGHT_BACK_MOTOR, RIGHT_TOP_BACK_MOTOR}, pros::MotorGear::blue);
pros::Motor intake_motor (INTAKE_MOTOR, pros::MotorGear::blue);
pros::Motor arm_motor (ARM_MOTOR, pros::MotorGear::red);
pros::Motor lift_motor (LIFT_MOTOR, pros::MotorGear::green);
pros::Motor lift_motor_2 (LIFT_MOTOR_2, pros::MotorGear::green);
pros::Motor bar_motor (BAR_MOTOR, pros::MotorGear::red); // change
pros::Motor claw_motor (CLAW_MOTOR, pros::MotorGear::green); // change


//pistons
pros::adi::DigitalOut matchloader (MATCHLOADER);
//pros::adi::DigitalOut lift (LIFT);
pros::adi::DigitalOut wing (WING);
pros::adi::DigitalOut hood (HOOD);
pros::adi::DigitalOut double_park(DOUBLEPARK);

//sensors
pros::Imu inertial (INERTIAL);
pros::Rotation horizontal_wheel (HORIZONTAL_WHEEL);
pros::Optical matchloader_sensor (MATCHLOADER_SENSOR);
pros::Rotation arm_sensor (ARM_SENSOR);
pros::AIVision ai_sensor (AI_SENSOR);
pros::Rotation vertical_wheel (VERTICAL_WHEEL);
pros::Distance distance (DISTANCE);
pros::AIVision::Color goal_colour = {.id=1, .red=159, .green=100, .blue=38, .hue_range=40, .saturation_range=.22};



//lemlib objects
lemlib::Drivetrain drivetrain (&left_motors, &right_motors, 10.428, lemlib::Omniwheel::NEW_325, 450, 2);

//drive curve
lemlib::ExpoDriveCurve throttle_curve(10, // joystick deadband out of 127
                                     15, // minimum output where drivetrain will move out of 127
                                     1 // expo curve gain
);
lemlib::ExpoDriveCurve turn_curve(10, // joystick deadband out of 127
                                    5, // minimum output where drivetrain will move out of 127
                                    0.75   // lower gain reduces turn sensitivity - old - 1.045
);

//rotational
lemlib::ControllerSettings angular_controller(1.9, //kP
                                              0, //kIx
                                              15, //kD
                                              7, //anti-windup
                                              0.1, //small error range (in)
                                              500, //small error timeout (ms)
                                              0, //large error range (in)
                                              500, //large error timeout(ms)
                                              0  //maximum accel
                                              ); 


lemlib::ControllerSettings lateral_controller(4.6,
                                             0.3, 
                                             5.75, 
                                             2, 
                                             .5, 
                                             500, 
                                             0, 
                                             500, 
                                             0 //TODO: TUNE SLEW
                                             );

lemlib::ControllerSettings arm_controller(1,
                                          0, 
                                          0.1, 
                                          0, 
                                          0, 
                                          0, 
                                          50, 
                                          0, 
                                          30
                                          );

// lemlib::TrackingWheel left_side_imes (&left_motors, lemlib::Omniwheel::NEW_325, -5.8525, 450);
// lemlib::TrackingWheel right_side_imes (&right_motors, lemlib::Omniwheel::NEW_325, 5.8525, 450);
// lemlib::OdomSensors sensors (&left_side_imes, &right_side_imes, nullptr, nullptr, &inertial);
/*https://www.youtube.com/watch?v=NXcamaqI6t4&t=322s
5/16 offset or 0.3125
forward and right are positive, while backward and left are negative.
*/
lemlib::TrackingWheel vertical_pod (&vertical_wheel, lemlib::Omniwheel::NEW_2, 0.3125,-1); // switch gear ratio to -1 to reverse
lemlib::TrackingWheel horizontal_pod(&horizontal_wheel, lemlib::Omniwheel::NEW_2, -3.5);
// define sensor group, nullptr if no sensor, & to dereference pointer
//&horizontal_pod
lemlib::OdomSensors sensors (&vertical_pod, nullptr, nullptr, nullptr, &inertial);

// define the chassis
lemlib::Chassis chassis (drivetrain, lateral_controller, angular_controller, sensors, &throttle_curve, &turn_curve);