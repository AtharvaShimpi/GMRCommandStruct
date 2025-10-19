#pragma once
void setMinimumPower(byte& currentPower,byte minimum)
{
	if(abs(currentPower) < minimum)
	{
		currentPower = minimum;
	}
}

unsigned short getArcLength(unsigned short degrees)
{
	return 2*PI*robotRadius*(degrees/(float)360.0);
}

unsigned short returnInDegrees(unsigned short target)
{
	return (180*target)/(float)(PI*wheelRadius);
}

byte percentFormula(unsigned short actualValue,short theoreticalValue,byte conversionValue)
{
	//writeDebugStreamLine("actual: %i theoretical: %i conversion: %i", actualValue, theoreticalValue, conversionValue);
	return ((abs(actualValue)/(float)abs(theoreticalValue))*abs(conversionValue));
}

byte percentError(unsigned short actualValue, short theoreticalValue,byte conversionValue)
{
	return abs((abs(actualValue)-abs(theoreticalValue))/(float)abs(theoreticalValue))*abs(conversionValue);
}

short convertAngleToDegrees(unsigned short degrees)
{
  return returnInDegrees(getArcLength(degrees));
}
