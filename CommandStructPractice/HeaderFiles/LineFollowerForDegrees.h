#pragma once
#include "Robot.h"

struct LineFollowerForDegrees
{
	Command commandType;
	bool isConfigured;
	byte rightPower;
	byte leftPower;

	short pad;
	unsigned short target;
};

void initLineFollowerForDegrees(unsigned short target, byte rightPower, byte leftPower)
{
	VERIFY(sizeof(LineFollowerForDegrees) <= sizeof(BaseCommand));
	LineFollowerForDegrees lineF;
	lineF.commandType = LINE_FOLLOWER_FOR_DEGREES;
	lineF.isConfigured = false;
	lineF.target = target;
	lineF.rightPower = rightPower;
	lineF.leftPower = leftPower;

	BaseCommand* storageLocation = &(robot.commands[robot.currentCommandIndex]);
	memcpy(storageLocation,lineF,sizeof(lineF));

	robot.currentCommandIndex++;
}



void configureLineFollower(LineFollowerForDegrees* data)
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

void finalizeLineFollower(LineFollowerForDegrees* data)
{
	data->isConfigured = false;
	motor[leftMotor] = 0;
	motor[rightMotor] = 0;
}

bool hasFoundLine(LineFollowerForDegrees* data)
{
		if(SensorValue[Light] > 50)
		{
			return true;
		}
		return false;
}

bool hasFollowedLine(LineFollowerForDegrees* data)
{
	if((unsigned short)nMotorEncoder[leftMotor] > data->target && (unsigned short)nMotorEncoder[rightMotor] > data->target)
	{
		return true;
	}
	if(hasFoundLine(data))
	{
		motor[leftMotor] = data->leftPower;
		motor[rightMotor] = 0;
		writeDebugStreamLine("Found a Line");
	}
	else
	{
		motor[rightMotor] = data->rightPower;
		motor[leftMotor] = 0;
	}
	return false;
}
