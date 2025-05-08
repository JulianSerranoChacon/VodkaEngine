#include "SliderComponent.h"

#include "../VDK_UI/UIManager.h"
#include "../VDK_UI/VDK_Slider.h"
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>

vdk_basic_components::SliderComponent::SliderComponent(const SliderComponent& other)
{
	_posX = other._posX;
	_posY = other._posY;
	_width = other._width;
	_height = other._height;

	_minValue = other._minValue;
	_maxValue = other._maxValue;
	_value = other._value;

	_name = other._name;	

	_material = other._material;
	_materialFront = other._materialFront;

	_uiManager = vdk_UI::UIManager::getInstance();
	_slider = other._slider;
}

void vdk_basic_components::SliderComponent::changePos(float x, float y)
{
	_posX = x;
	_posY = y;
}

void vdk_basic_components::SliderComponent::changeSize(float width, float height)
{
	_width = width;
	_height = height;
}

void vdk_basic_components::SliderComponent::changeMaterial(std::string mat)
{
	_material = mat;
	_slider->setMaterialName(_material);
}

void vdk_basic_components::SliderComponent::changeMaterialFront(std::string mat)
{
	_materialFront = mat;
	_slider->setFillabletMaterialName(_materialFront);
}

void vdk_basic_components::SliderComponent::setMinValue(float min)
{
	_minValue = min;
	_slider->setMinValue(min);
}

void vdk_basic_components::SliderComponent::setMaxValue(float max)
{
	_maxValue = max;
	_slider->setMaxValue(max);
}

void vdk_basic_components::SliderComponent::setValue(float val)
{
	_value = val;
	_slider->updateValue(val);
}

void vdk_basic_components::SliderComponent::awake()
{
	_uiManager = vdk_UI::UIManager::getInstance();
	_slider = _uiManager->createSlider(_name + std::to_string(getUID()), _value, _minValue, _maxValue);
	
	_slider->setMaterialName(_material);
	_slider->setFillabletMaterialName(_materialFront);
	_slider->setPosition(_posX,_posY);
	_slider->setDimensions(_width, _height);
}

void vdk_basic_components::SliderComponent::update()
{
	_slider->setPosition(_posX, _posY);
	_slider->setDimensions(_width, _height);

	_slider->updateValue(_value);
}

void vdk_basic_components::SliderComponent::onEnable()
{
	if (_slider != nullptr)_slider->show();
}

void vdk_basic_components::SliderComponent::onDisable()
{
	if (_slider != nullptr)_slider->hide();
}


void vdk_basic_components::SliderComponent::onDestroy()
{
	if (_slider != nullptr) {
		delete _slider;
		_slider = nullptr;
	}
}

void vdk_basic_components::SliderComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	try
	{
		_posX = getValue<float>(map, "posX");
		_posY = getValue<float>(map, "posY");
		_width = getValue<float>(map, "width");
		_height = getValue<float>(map, "height");

		_minValue = getValue<float>(map, "minValue");
		_maxValue = getValue<float>(map, "maxValue");
		_value = getValue<float>(map, "value");

		_name = getValue<std::string>(map, "name");

		_material = getValue<std::string>(map, "material");
		_materialFront = getValue<std::string>(map, "materialFillable");
	}
	catch (vdk_Utils::VdkException& e)
	{
		throw;
	}
}
