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

	TurnByMotionProfile tProfile;
	//tProfile.commandType = TURN_BY_MOTION_PROFILE;
	if(isRecoveryCommand)
	{
		tProfile.commandType = TURN_BY_MOTION_PROFILE_RECOVERY;
	}
	tProfile.isConfigured = false;
	unsigned short leftInArcLength = getArcLength(leftTarget);
	unsigned short leftTargetInDegrees = returnInDegrees(leftInArcLength);
	unsigned short rightInArcLength = getArcLength(rightTarget);
	unsigned short rightTargetInDegrees = returnInDegrees(rightInArcLength);
	tProfile.rightTarget = rightTargetInDegrees;
	tProfile.leftTarget = leftTargetInDegrees;
	tProfile.rightMaxPower = rightMaxPower;
	tProfile.leftMaxPower = leftMaxPower;
	tProfile.leftMinPower = leftMinPower;
	tProfile.rightMinPower = rightMinPower;

	tProfile.leftMotion.velocityState = DoNothing;
	initMotorData(tProfile.leftMotorData,0,leftMotor,0,0,0,0.8,0.005);
	tProfile.hasLeftCompleted = false;

	tProfile.rightMotion.velocityState = DoNothing;
	initMotorData(tProfile.rightMotorData,0,rightMotor,0,0,0,0.8,0.005);
	tProfile.hasRightCompleted = false;

	BaseCommand*storageLocation = &(robot.commands[robot.currentCommandIndex]);
	memcpy(storageLocation,tProfile,sizeof(tProfile));

	robot.currentCommandIndex++;
}



void configureTurnByMotionProfile(TurnByMotionProfile* data)
{

	if(data->isConfigured)
	{
		return;
	}
	writeDebugStreamLine("currentCommandIndex: %i", robot.currentCommandIndex);

	nMotorEncoder[leftMotor] = 0;
	nMotorEncoder[rightMotor] = 0;

	data->isConfigured = true;

}

void finalizeTurnByMotionProfile(TurnByMotionProfile* data)
{
	data->isConfigured = false;
	data->hasRightCompleted = false;
	data->hasLeftCompleted = false;
	motor[leftMotor] = 0;
	motor[rightMotor] = 0;
}

bool hasTurnedTrapezoid(TurnByMotionProfile* data)
{

	if(!data->hasRightCompleted)
	{
		data->hasRightCompleted = trapezoidProfile(data->rightMotorData,data->rightMotion,data->rightTarget,AcceleratingPeriod,DeceleratingPeriod,data->rightMaxPower,data->rightMinPower);
	}
	if(!data->hasLeftCompleted)
	{
		data->hasLeftCompleted = trapezoidProfile(data->leftMotorData,data->leftMotion,data->leftTarget,AcceleratingPeriod,DeceleratingPeriod,data->leftMaxPower,data->leftMinPower);
	}

	if(data->hasRightCompleted == true && data->hasLeftCompleted == true)
	{
		writeDebugStreamLine("rightTarget(Arc Length): %i",data->rightTarget);
		writeDebugStreamLine("leftTarget(Arc Length): %i",data->leftTarget);
		return true;
	}

	return false;
}
