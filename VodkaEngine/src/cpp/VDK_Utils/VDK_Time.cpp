#pragma once

#include "VDK_Time.h"

#include "VDK_Debug/DebugMain.h"



using namespace vdk_debug;


namespace vdk_Utils {

	double Time::_deltaTime = 0;
	double Time::_fixedDeltaTime = 0;

	//inicializamos el timeScale a 1 
	double Time::_timeScale = 1;

	Time* Time::_instance = nullptr;


	Time* Time::getInstance() {
		return _instance;
	}

	void Time::init() {

		if (_instance == nullptr)
		{
			vdk_debug::log("Inicializando Time...");

			_instance = new Time();
			_deltaTime = 0;
			_fixedDeltaTime = 0;

			vdk_debug::log("Time inicializado");
		}
	}

	void Time::close() {
		vdk_debug::log("Cerrando Time...");

		delete _instance;
		_instance = nullptr;

		vdk_debug::log("Time cerrado");
	}

	double Time::getDeltaTime() {
		return _deltaTime * _timeScale;
	}

	double Time::getFixedDeltaTime() {
		return _fixedDeltaTime * _timeScale;
	}

	void Time::setTimeScale(double scale)
	{
		if (scale >= 0) {
			_timeScale = scale;
		}
		else {
			warning("No puedes establecer un timeScale negativo");
		}

	}

	double Time::getTimeScale()
	{
		return _timeScale;
	}

	double Time::getRealDeltaTime()
	{
		return _deltaTime;
	}

	double Time::getRealFixedDeltaTime()
	{
		return _fixedDeltaTime;
	}

	void Time::setDeltaTime(double t) {
		_deltaTime = t;
	}

	void Time::setFixedDeltaTime(double t) {
		_fixedDeltaTime = t;
	}

}

