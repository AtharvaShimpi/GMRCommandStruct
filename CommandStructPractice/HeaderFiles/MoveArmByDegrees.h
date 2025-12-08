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
	MoveArmByDegrees moveArmByDegrees;
	moveArmByDegrees.commandType = MOVE_ARM_BY_DEGREES;
	if(isRecoveryCommand)
	{
		moveArmByDegrees.commandType = MOVE_ARM_BY_DEGREES_RECOVERY;
	}
	moveArmByDegrees.isConfigured = false;
	moveArmByDegrees.armPower = armPower;
	moveArmByDegrees.target = target;

	BaseCommand* storageLocation = &(robot.commands[robot.currentCommandIndex]);
	memcpy(storageLocation,moveArmByDegrees,sizeof(moveArmByDegrees));

	robot.currentCommandIndex++;

}



void configureMoveArmByDegrees(MoveArmByDegrees* data)
{

	if(data->isConfigured)
	{
		return;
	}
	writeDebugStreamLine("currentCommandIndex: %i", robot.currentCommandIndex);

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
			displayTextLine(5, "Target %i", data->target);
			return true;
		}

		motor[armMotor] = data->armPower;

		return false;
}
