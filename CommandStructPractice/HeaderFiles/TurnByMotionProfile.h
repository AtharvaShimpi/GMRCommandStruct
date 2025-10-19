#pragma once
#include "Robot.h"
#include "Trapezoid Motion Profile/HelperFunctions.h"
#include "Trapezoid Motion Profile/MotorFunctions.h"
#include "Trapezoid Motion Profile/TrapezoidMotionProfile.h"
#include "Trapezoid Motion Profile/DrivetrainFunctions.h"

struct TurnByMotionProfile
{
	Command commandType;
	bool isConfigured;
	bool hasRightCompleted;
	bool hasLeftCompleted;

	byte rightMaxPower;
	byte leftMaxPower;
	byte rightMinPower;
	byte leftMinPower;

	MotorData rightMotorData;
	MotorData leftMotorData;
	MotionStruct rightMotion;
	MotionStruct leftMotion;


	unsigned short rightTarget;
	unsigned short leftTarget;

};

void initTurnByMotionProfile(unsigned short rightTarget, unsigned short leftTarget, byte rightMaxPower, byte leftMaxPower, byte rightMinPower, byte leftMinPower, bool isRecoveryCommand = false)
{
	VERIFY(sizeof(TurnByMotionProfile) <= sizeof(BaseCommand));

	TurnByMotionProfile* data = (TurnByMotionProfile*)robot->commands[robot->currentCommandIndex];

	data->commandType = TURN_BY_MOTION_PROFILE;

	if(isRecoveryCommand)
	{
		//data->commandType = TURN_BY_MOTION_PROFILE_RECOVERY;
	}
	data->isConfigured = false;

	data->rightTarget = rightTarget;
	data->leftTarget = leftTarget;

	data->rightMaxPower = rightMaxPower;
	data->leftMaxPower = leftMaxPower;
	data->rightMinPower = rightMinPower;
	data->leftMinPower = leftMinPower;

	data->leftMotion.velocityState = DoNothing;
	initMotorData(data->leftMotorData, 0, leftMotor, 0, 0,0,0.8,0.005);
	data->hasLeftCompleted = false;

	data->rightMotion.velocityState = DoNothing;
	initMotorData(data->rightMotorData, 0, rightMotor, 0, 0,0,0.8,0.005);
	data->hasRightCompleted = false;

	robot->currentCommandIndex++;
}



void configureTurnByMotionProfile(TurnByMotionProfile* data)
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

void finalizeTurnByMotionProfile(TurnByMotionProfile* data)
{
	data->isConfigured = false;
	motor[leftMotor] = 0;
	motor[rightMotor] = 0;
}

bool hasTurnedTrapezoid(TurnByMotionProfile* data)
{
	unsigned short leftInArcLength = getArcLength(data->leftTarget);
	unsigned short leftTargetInDegrees = returnInDegrees(leftInArcLength);
	unsigned short rightInArcLength = getArcLength(data->rightTarget);
	unsigned short rightTargetInDegrees = returnInDegrees(rightInArcLength);

	if(!data->hasRightCompleted)
	{
		data->hasRightCompleted = trapezoidProfile(data->rightMotorData,data->rightMotion,rightTargetInDegrees,AcceleratingPeriod,DeceleratingPeriod,data->rightMaxPower,data->rightMinPower);
	}
	if(!data->hasLeftCompleted)
	{
		data->hasLeftCompleted = trapezoidProfile(data->leftMotorData,data->leftMotion,leftTargetInDegrees,AcceleratingPeriod,DeceleratingPeriod,data->leftMaxPower,data->leftMinPower);
	}

	if(data->hasRightCompleted == true && data->hasLeftCompleted == true)
	{
		return true;
	}

	return false;
}
