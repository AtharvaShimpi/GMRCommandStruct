#pragma once
#include "Robot.h"

struct MoveByDegrees
{
	//STAN: Arrange your struct in 4-byte increments, to avoid "splitting" (mis-aligning) any data type
	Command commandType;
	bool isConfigured;
	byte rightPower;
	byte leftPower;

	unsigned short target;	//STAN: This is a valid position for unsigned short when this command is stored in the byte[] backing store
};

void initMoveByDegrees(byte rightPower, byte leftPower, unsigned short target, bool isRecovery = false)
{
	VERIFY(sizeof(MoveByDegrees) <= sizeof(BaseCommand));

	MoveByDegrees mDegrees;
	mDegrees.commandType = MOVE_BY_DEGREES;
	mDegrees.isConfigured = false;
	mDegrees.rightPower = rightPower;
	mDegrees.leftPower = leftPower;
	mDegrees.target = target;

	BaseCommand* storageLocation = &(robot.commands[robot.currentCommandIndex]);
	memcpy(storageLocation,mDegrees,sizeof(mDegrees));

	robot.currentCommandIndex++;

}

void configureMoveByDegrees(MoveByDegrees* data)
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

void finalizeMoveByDegrees(MoveByDegrees* data)
{
	data->isConfigured = false;
	motor[leftMotor] = 0;
	motor[rightMotor] = 0;
}

bool hasMovedInDegrees (const MoveByDegrees* data)
{
		if(abs(nMotorEncoder[leftMotor]) > abs(data->target) && abs(nMotorEncoder[rightMotor]) > abs(data->target))
		{
			return true;
		}

		displayTextLine(5, "Target %i", data->target);
		motor[leftMotor] = data->leftPower;
		motor[rightMotor] = data->rightPower;

		return false;
}
