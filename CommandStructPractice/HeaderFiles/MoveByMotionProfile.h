#pragma once
#include "Robot.h"
#include "Trapezoid Motion Profile/HelperFunctions.h"
#include "Trapezoid Motion Profile/MotorFunctions.h"
#include "Trapezoid Motion Profile/TrapezoidMotionProfile.h"
#include "Trapezoid Motion Profile/DrivetrainFunctions.h"



struct MoveByMotionProfile
{
	Command commandType;		// size; 1
	bool isConfigured;			// 1
	byte maxPower;          //1
	byte minPower;          //1


	MotorData rightMotorData; //8 (2, 1, 1, 1, 1, 1, 1)
	MotorData leftMotorData; //8 (2, 1, 1, 1, 1, 1, 1)
	MotionStruct rightMotion; //1
	MotionStruct leftMotion; //1

	bool hasRightCompleted; //1
	bool hasLeftCompleted; //1
	unsigned short target; //2
};

void initMoveByMotionProfile(unsigned short target, byte maxPower, byte minPower,bool isRecoveryCommand = false)
{
	VERIFY(sizeof(MoveByMotionProfile) <= sizeof(BaseCommand));

	MoveByMotionProfile mprofile;
	mprofile.commandType = MOVE_BY_MOTION_PROFILE;
	if(isRecoveryCommand)
	{
		mprofile.commandType = MOVE_BY_MOTION_PROFILE_RECOVERY;
	}
	mprofile.isConfigured = false;
	mprofile.target = target;
	mprofile.maxPower = maxPower;
	mprofile.minPower = minPower;

	mprofile.leftMotion.velocityState = DoNothing;
	initMotorData(mprofile.leftMotorData,0,leftMotor,0,0,0,0.8,0.005);
	mprofile.hasLeftCompleted = false;

	mprofile.rightMotion.velocityState = DoNothing;
	initMotorData(mprofile.rightMotorData,0,rightMotor,0,0,0,0.8,0.005);
	mprofile.hasRightCompleted = false;

	BaseCommand*storageLocation = &(robot.commands[robot.currentCommandIndex]);
	memcpy(storageLocation,mprofile,sizeof(mprofile));

	robot.currentCommandIndex++;
}



void configureMoveByMotionProfile(MoveByMotionProfile* data)
{

	if(data->isConfigured)
	{
		return;
	}
	writeDebugStreamLine("currentCommandIndex: %i", robot.currentCommandIndex);

	nMotorEncoder[leftMotor] = 0;
	nMotorEncoder[rightMotor] = 0;
	data->hasLeftCompleted = false;
	data->hasRightCompleted = false;
	data->isConfigured = true;

}

void finalizeMoveByMotionProfile(MoveByMotionProfile* data)
{
	data->isConfigured = false;
	motor[leftMotor] = 0;	motor[rightMotor] = 0;
}

bool hasMovedTrapezoidWithInput(MoveByMotionProfile* data, unsigned short target, byte maxPower, byte minPower)
{
	if(!data->hasRightCompleted)
	{
		data->hasRightCompleted = trapezoidProfile(data->rightMotorData,data->rightMotion,target,AcceleratingPeriod,DeceleratingPeriod,maxPower,minPower);
	}
	if(!data->hasLeftCompleted)
	{
		data->hasLeftCompleted = trapezoidProfile(data->leftMotorData,data->leftMotion,target,AcceleratingPeriod,DeceleratingPeriod,maxPower,minPower);
	}

	if(data->hasRightCompleted == true && data->hasLeftCompleted == true)
	{
		return true;
	}

	return false;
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
