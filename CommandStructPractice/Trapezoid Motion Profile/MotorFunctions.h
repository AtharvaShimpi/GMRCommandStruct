#pragma once
//fix this headerfile
#define maxVelocity 91.0
struct MotorData
{

	short prevPosition;
	tMotor port;
	byte kI;

	byte kP;
	byte velocity;
	byte velocityTarget;
	byte integral;
};

void debugMotorSelect(MotorData data)
{
	string motors[] =
	{
		"NoMotor",
		"RightMotor",
		"LeftMotor"
	};
	writeDebugStream("%s",motors[data.port]);
}

void initMotorData(MotorData data, short prevPosition, tMotor myMotor, byte velocity,byte velocityTarget, byte integral, byte kI,byte kP)
{
	data.prevPosition = prevPosition;
	data.port = myMotor;
	data.velocity = velocity;
	data.velocityTarget = velocityTarget;
	data.integral = integral;
	data.kP = kP;
	data.kI = kI;
}
byte getVelocityPercentage(MotorData data)
{
			byte position = nMotorEncoder[data.port];
			data.velocity = (position-data.prevPosition)*100.0/maxVelocity;
	  	data.prevPosition = nMotorEncoder[data.port];
	  	return data.velocity;
}
byte maintainVelocity(MotorData data, byte targetVelocity)
{
	//make sure to make this able to go backwards
	byte velocityPercent = getVelocityPercentage(data);

	byte error = fabs(targetVelocity) - fabs(velocityPercent);
	data.integral = fabs(data.integral) + error;
	if(data.integral > 30)
	{
		data.integral = 30;
	}

	return error*data.kP + data.integral*data.kI + fabs(targetVelocity);

}

bool hasMovedByDegrees(MotorData& data, short target)
{
	if(abs(nMotorEncoder[data.port]) >= abs(target))
	{
		return true;
	}
	//writeDebugStreamLine("encoder: %i target: %i",nMotorEncoder[data.port],target);
	return false;
}
