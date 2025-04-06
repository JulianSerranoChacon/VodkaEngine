#include "VDK_Slider.h"
#include <OgreOverlayManager.h>
#include <UIManager.h>
#include "VDK_Panel.h"
#include <OgreOverlayContainer.h>
#include <OgreTextureManager.h>
#include <OgreOverlaySystem.h> 
#include <OgreMath.h>


vdk_UI::VDK_Slider::VDK_Slider(std::string name, float value, float minValue, float maxValue,
    DIRECTION direction ,FILLMODE fillMode):
    _value(value), _maxValue(maxValue),_minValue(minValue), _fillMode(fillMode)
{
    cont = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", name));

    el = cont;

    _front = UIManager::getInstance()->createPanel(name + "frontSlider");
    _back = UIManager::getInstance()->createPanel(name + "backSlider");

    addChild(_back);
    addChild(_front);

}

VDK_API void vdk_UI::VDK_Slider::setFillabletMaterialName(std::string materialName)
{
    _back->setMaterialName(materialName);
}

VDK_API void vdk_UI::VDK_Slider::updateValue(float value)
{
    _value = value;
    Ogre::Math::Clamp(value, _minValue, _maxValue);

    // Calcular el porcentaje del valor respecto al rango
    float ratio = (_value - _minValue) / (_maxValue - _minValue);

    updateUI(ratio);
}

VDK_API void vdk_UI::VDK_Slider::setMaxValue(float maxValue)
{
    _maxValue = maxValue;
    updateValue(_value);
}

VDK_API void vdk_UI::VDK_Slider::setMinValue(float minValue)
{
    _minValue = minValue;
    updateValue(_value);
}

void vdk_UI::VDK_Slider::updateUI(float ratio)
{
    switch(_fillMode)
    {
        case vdk_UI::FILLMODE::FILL:
            fillUI(ratio);
            break;
        case vdk_UI::FILLMODE::RESIZE:
            resizeUI(ratio);
            break;
        default:
            break;
    }
}

void vdk_UI::VDK_Slider::fillUI(float ratio)
{
    switch(_direction)
    {
        case vdk_UI::DIRECTION::RIGHTTOLEFT:
            _front->setPosition(_front->getLeft() - ratio, _front->getTop()); 
            break;
        case vdk_UI::DIRECTION::LEFTTORIGHT:
            _front->setPosition(_front->getLeft() + ratio, _front->getTop());
            break;
        case vdk_UI::DIRECTION::DOWNTOUP:
            _front->setPosition(_front->getLeft(), _front->getTop() + ratio);
            break;
        case vdk_UI::DIRECTION::UPTODOWN:
            _front->setPosition(_front->getLeft(), _front->getTop() + ratio);
            break;
        default:
            break;
    }
}

void vdk_UI::VDK_Slider::resizeUI(float ratio)
{
    switch(_direction)
    {
        case vdk_UI::DIRECTION::RIGHTTOLEFT:
            _front->setDimensions(ratio,_front->getHeight());
            break;
        case vdk_UI::DIRECTION::LEFTTORIGHT:
            _front->setDimensions(ratio, _front->getHeight());
            _front->setPosition(_front->getLeft() + ratio, _front->getTop());
            break;
        case vdk_UI::DIRECTION::DOWNTOUP:
            _front->setDimensions(_front->getWidth(), ratio);
            _front->setPosition(_front->getLeft(), _front->getTop() - ratio);
            break;
        case vdk_UI::DIRECTION::UPTODOWN:
            _front->setDimensions(_front->getWidth(), ratio);
            break;
        default:
            break;
    }
}
