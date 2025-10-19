#pragma once
#include "Robot.h"

struct MoveArmByDegrees
{
	//STAN: Arrange your struct in 4-byte increments, to avoid "splitting" (mis-aligning) any data type
	Command commandType;
	bool isConfigured;
	byte armPower;
	byte pad;

	unsigned short target;	//STAN: This is a valid position for unsigned short when this command is stored in the byte[] backing store
};

void initMoveArmByDegrees(byte armPower, unsigned short target,bool isRecoveryCommand = false)
{
	VERIFY(sizeof(MoveArmByDegrees) <= sizeof(BaseCommand));

	MoveArmByDegrees* data = (MoveArmByDegrees*)robot->commands[robot->currentCommandIndex];

	data->commandType = MOVE_ARM_BY_DEGREES;
	if(isRecoveryCommand)
	{
		//data->commandType = MOVE_ARM_BY_DEGREES_RECOVERY;
	}
	data->isConfigured = false;

	data->armPower = armPower;

	data->target = target;

	robot->currentCommandIndex++;
}



void configureMoveArmByDegrees(MoveArmByDegrees* data)
{

	if(data->isConfigured)
	{
		return;
	}
	writeDebugStreamLine("currentCommandIndex: %i", robot->currentCommandIndex);

	nMotorEncoder[armMotor] = 0;

	data->isConfigured = true;
}

void finalizeMoveArmByDegrees(MoveArmByDegrees* data)
{
	data->isConfigured = false;
	motor[armMotor] = 0;
}

bool hasArmMovedInDegrees (const MoveArmByDegrees* data)
{
		if(abs(nMotorEncoder[armMotor]) > abs(data->target))
		{
			return true;
		}

		displayTextLine(5, "Target %i", data->target);
		motor[armMotor] = data->armPower;

		return false;
}
