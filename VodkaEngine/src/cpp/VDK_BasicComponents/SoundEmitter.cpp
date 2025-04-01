#include "SoundEmitter.h"

void vdk_basic_components::SoundEmitter::initSerializedFields(std::string soundPath,std::string soundID, float mindistance,float maxdistance,
                                                              int soundGroup, bool paused, bool loop)
{
    _soundPath = soundPath;
    _soundID = soundID;
    _minDistance = mindistance;
    _maxDistance = maxdistance;
    _soundGroup = soundGroup;
    _paused = paused;
    _loop = loop;

}
