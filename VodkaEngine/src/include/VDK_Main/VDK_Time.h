#pragma once
#ifndef VDK_TIME_H //IMPORTANTE, CAMBIADO PARA NO DAR CONFLICTOS CON TIME.H DE CTIME
#define VDK_TIME_H





namespace vdk_main {


class EngineCore;

class Time {


public:

	inline static double getDeltaTime() {
		return _deltaTime;
	}


private:


	inline static void setDeltaTime(double t) {
		_deltaTime = t;
	}


	static double _deltaTime;



	friend EngineCore;
};





}







#endif // !TIME_H
