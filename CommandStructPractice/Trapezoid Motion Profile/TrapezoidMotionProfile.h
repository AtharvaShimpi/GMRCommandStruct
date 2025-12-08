#pragma once
#include "MotorFunctions.h"
#include "HelperFunctions.h"
enum MotionState
{
	DoNothing,
	Accelerating,
	NotAccelerating,
	Decelerating,
};
struct MotionStruct
{
	MotionState velocityState;
}
void debugMotionStates(MotionState currentState,MotionState nextState)
{
	string states[] =
	{
		"Idle3",
		"Accelerating",
		"NotAccelerating",
		"Decelerating"
	};

	writeDebugStreamLine("******************************MotionStatesChange***********************************************");
	writeDebugStreamLine("%s -> %s",states[currentState], states[nextState]);

}
void changeMotionStates(MotionState& currentState,MotionState nextState)
{
	debugMotionStates(currentState, nextState);
	currentState = nextState;
}
bool trapezoidProfile(MotorData data,MotionStruct motion,unsigned short target,unsigned short acceleratingPeriod,unsigned short deceleratingPeriod,byte maxPower,byte minPower)
{
	byte direction = sgn(maxPower);
	unsigned short acceleratingDistance = acceleratingPeriod;
	unsigned short deceleratingDistance = deceleratingPeriod;
	unsigned short notAcceleratingDistance = target - acceleratingPeriod - deceleratingPeriod;
	switch(motion.velocityState)
	{
		case DoNothing:
		{
			if(target >= acceleratingPeriod + deceleratingPeriod)
			{
				notAcceleratingDistance = target - acceleratingPeriod - deceleratingPeriod;
			}
			else if (target == 0)
			{
				return true;
			}
			changeMotionStates(motion.velocityState,Accelerating);
		}
		break;
		case Accelerating:
		{

			byte power = maintainVelocity(data, percentFormula(nMotorEncoder[data.port],acceleratingDistance,maxPower));


			setMinimumPower(power,minPower);
			if(data.port == rightMotor)
			{
				datalogAddValueWithTimeStamp(1, motor[data.port]);
			}
			else
			{
				datalogAddValueWithTimeStamp(2, motor[data.port]);
			}
			motor[data.port] = power*direction;
			if(hasMovedByDegrees(data,acceleratingDistance))
			{
				//("In Accelerating");
				nMotorEncoder[data.port] = 0;
				debugMotorSelect(data);
				changeMotionStates(motion.velocityState,NotAccelerating);
			}
		}
		break;
		case NotAccelerating:
		{

			byte power = maintainVelocity(data,abs(maxPower));
			motor[data.port] = power*direction;

			if(data.port == rightMotor)
			{
				datalogAddValueWithTimeStamp(1, motor[data.port]);
			}
			else
			{
				datalogAddValueWithTimeStamp(2, motor[data.port]);
			}
			if(hasMovedByDegrees(data,notAcceleratingDistance))
			{
				nMotorEncoder[data.port] = 0;
				debugMotorSelect(data);
				changeMotionStates(motion.velocityState,Decelerating);
			}
		}
		break;
		case Decelerating:
		{
			 byte power = maintainVelocity(data,percentError(nMotorEncoder[data.port],deceleratingDistance,maxPower));
			 setMinimumPower(power,minPower);
			 motor[data.port] = power*direction;

			if(data.port == rightMotor)
			{
				datalogAddValueWithTimeStamp(1, motor[data.port]);
			}
			else
			{
				datalogAddValueWithTimeStamp(2, motor[data.port]);
			}
			if(hasMovedByDegrees(data,deceleratingDistance))
			{

				nMotorEncoder[data.port] = 0;
				debugMotorSelect(data);
				motor[data.port] = 0;
				motion.velocityState = DoNothing;
				return true;
			}
		}
		break;
 	}
	return false;
}
