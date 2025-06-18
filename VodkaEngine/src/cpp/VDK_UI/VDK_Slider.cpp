#include "VDK_Slider.h"
#include <OgreOverlayManager.h>
#include <UIManager.h>
#include "VDK_Panel.h"
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <OgreMath.h>


#include "VdkException.h"
#include "DebugMain.h"

vdk_UI::VDK_Slider::VDK_Slider(std::string name, float value, float minValue, float maxValue,
    DIRECTION direction /*, FILL_MODE fillMode*/) :
    _value(value), _maxValue(maxValue),_minValue(minValue), _direction(direction)//, _fillMode(fillMode)
{
    cont = static_cast<Ogre::OverlayContainer *>(
        Ogre::OverlayManager::getSingletonPtr()->createOverlayElement("Panel", name));

    elem = cont;

    //_front = UIManager::getInstance()->createPanel(name + "frontSlider");    
    _front = new VDK_Panel(name + "frontSlider");
    
    addChild(_front);
    //Por defecto el metodo de relleno es por resize. En un futuro puede que se proponga la
    //opcion de tambien hacerlo por el metodo FILL
    _fillMode = FILL_MODE::RESIZE;
}

vdk_UI::VDK_Slider::~VDK_Slider()
{    
    if (_front != nullptr) {
        delete _front;
    }
}

VDK_API void vdk_UI::VDK_Slider::setFillabletMaterialName(std::string materialName)
{
    try {
        _front->setMaterialName(materialName);
    }
    catch (Ogre::Exception e) {
        throw vdk_Utils::VdkException(e.getDescription().c_str());
    }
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

VDK_API void vdk_UI::VDK_Slider::setDimensions(float widht, float height)
{
    elem->setDimensions(widht, height);

    float value = _value;
    Ogre::Math::Clamp(value, _minValue, _maxValue);

    // Calcular el porcentaje del valor respecto al rango
    float ratio = 0;
	if ((_value - _minValue) == 0 && (_maxValue -_minValue) == 0)
	{
		vdk_debug::warning(vdk_debug::getLoc(), "VDK_UI (Slider): _ratio = 0/0! seteando ratio a 0...");
	}
    else 
    {
        ratio = (_value - _minValue) / (_maxValue - _minValue);
    }
	// Actualizar la UI
    updateUI(ratio);
}

void vdk_UI::VDK_Slider::updateUI(float ratio)
{
    switch(_fillMode)
    {
        case vdk_UI::FILL_MODE::FILL:
            fillUI(ratio);
            break;
        case vdk_UI::FILL_MODE::RESIZE:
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
            _front->setDimensions(ratio * cont->getWidth(),cont->getHeight());
            _front->setPosition(cont->getWidth() - _front->getWidth(), 0);
            break;
        case vdk_UI::DIRECTION::LEFTTORIGHT:
            _front->setDimensions(ratio * cont->getWidth(), cont->getHeight());
            _front->setPosition(0, 0);
            break;
        case vdk_UI::DIRECTION::DOWNTOUP:
            _front->setDimensions(cont->getWidth(), ratio * cont->getHeight());
            _front->setPosition(0, cont->getHeight() - _front->getHeight());
            break;
        case vdk_UI::DIRECTION::UPTODOWN:
            _front->setDimensions(cont->getWidth(), ratio * cont->getHeight());
            _front->setPosition(0, 0);
            break;
        default:
            break;
    }
}
