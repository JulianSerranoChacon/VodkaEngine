#pragma once

#ifndef SINBAD_TEST_DANCE_H
#define SINBAD_TEST_DANCE_H

#include "VDK_EC/Scene.h"

namespace vdk_basic_components 
{
    class RenderObject;
}

class SinbadTestDance : public vdk_EC::Component
{
public:
    void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

    void onEnable() override;

private:
    vdk_basic_components::RenderObject* _renderObject = nullptr;
};

#endif // !SINBAD_TEST_DANCE_H
