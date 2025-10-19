#pragma once
#include "Robot.h"
#include "Trapezoid Motion Profile/HelperFunctions.h"
#include "Trapezoid Motion Profile/MotorFunctions.h"
#include "Trapezoid Motion Profile/TrapezoidMotionProfile.h"
#include "Trapezoid Motion Profile/DrivetrainFunctions.h"



struct MoveByMotionProfile
{
	Command commandType;
	bool isConfigured;
	byte maxPower;
	byte minPower;


	MotorData rightMotorData;
	MotorData leftMotorData;
	MotionStruct rightMotion;
	MotionStruct leftMotion;

	bool hasRightCompleted;
	bool hasLeftCompleted;
	unsigned short target;
};

void initMoveByMotionProfile(unsigned short target, byte maxPower, byte minPower,bool isRecoveryCommand = false)
{
	VERIFY(sizeof(MoveByMotionProfile) <= sizeof(BaseCommand));

	MoveByMotionProfile* data = (MoveByMotionProfile*)robot->commands[robot->currentCommandIndex];

	data->commandType = MOVE_BY_MOTION_PROFILE;

	if(isRecoveryCommand)
	{
		//data->commandType = MOVE_BY_MOTION_PROFILE_RECOVERY;
	}

	data->isConfigured = false;

	data->target = target;

	data->maxPower = maxPower;
	data->minPower = minPower;


	data->leftMotion.velocityState = DoNothing;
	initMotorData(data->leftMotorData, 0, leftMotor, 0, 0,0,0.8,0.005);
	data->hasLeftCompleted = false;

	data->rightMotion.velocityState = DoNothing;
	initMotorData(data->rightMotorData, 0, rightMotor, 0, 0,0,0.8,0.005);
	data->hasRightCompleted = false;

	robot->currentCommandIndex++;
}



void configureMoveByMotionProfile(MoveByMotionProfile* data)
{

	if(data->isConfigured)
	{
		return;
	}
	writeDebugStreamLine("currentCommandIndex: %i", robot->currentCommandIndex);

	nMotorEncoder[leftMotor] = 0;
	nMotorEncoder[rightMotor] = 0;

	data->isConfigured = true;

}

void finalizeMoveByMotionProfile(MoveByMotionProfile* data)
{
	data->isConfigured = false;
	motor[leftMotor] = 0;
	motor[rightMotor] = 0;
}

bool hasMovedTrapezoidForward(MoveByMotionProfile* data)
{
	if(!data->hasRightCompleted)
	{
		data->hasRightCompleted = trapezoidProfile(data->rightMotorData,data->rightMotion,data->target,AcceleratingPeriod,DeceleratingPeriod,data->maxPower,data->minPower);
	}
	if(!data->hasLeftCompleted)
	{
		data->hasLeftCompleted = trapezoidProfile(data->leftMotorData,data->leftMotion,data->target,AcceleratingPeriod,DeceleratingPeriod,data->maxPower,data->minPower);
	}

	if(data->hasRightCompleted == true && data->hasLeftCompleted == true)
	{
		return true;
	}

	return false;
}
