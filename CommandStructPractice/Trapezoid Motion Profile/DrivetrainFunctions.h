#pragma once
#include "MotorFunctions.h"
//fix header file
struct Drivetrain
{
	MotorData rightMotorData;
	MotorData leftMotorData;
	MotionStruct rightMotionData;
	MotionStruct leftMotionData;
	bool isRightComplete;
	bool isLeftComplete;
}
/*
void initDrivetrain (Drivetrain drivetrain, tMotor rightMotorPort, tMotor leftMotorPort, MotionState rightMotionState, MotionState leftMotionState)
{
	initMotorData(drivetrain.rightMotorData,rightMotorPort);
	initMotorData(drivetrain.leftMotorData,leftMotorPort);
	drivetrain.rightMotionData.velocityState = rightMotionState;
	drivetrain.leftMotionData.velocityState = leftMotionState;
	drivetrain.isRightComplete = false;
	drivetrain.isLeftComplete = false;
}

bool moveToDegrees(Drivetrain drivetrain,float rightTarget,float leftTarget,int maxPower,int minPower,float acceleratingPeriodScale,float deceleratingPeriodScale)
{
	displayTextLine(1,"%i",drivetrain.rightMotorData);
	displayTextLine(3,"%i",drivetrain.leftMotorData);
	if(!drivetrain.isRightComplete)
	{
  	drivetrain.isRightComplete = trapezoidProfile(drivetrain.rightMotorData,drivetrain.rightMotionData,rightTarget,25,50,maxPower,minPower);
  }
  if(!drivetrain.isLeftComplete)
  {
  	drivetrain.isLeftComplete = trapezoidProfile(drivetrain.leftMotorData,drivetrain.leftMotionData,leftTarget,25,50,maxPower,minPower);
	}
	if(drivetrain.isRightComplete && drivetrain.isLeftComplete)
	{
		drivetrain.isRightComplete = false;
		drivetrain.isLeftComplete = false;
		return true;
	}
	return false;
}*/
