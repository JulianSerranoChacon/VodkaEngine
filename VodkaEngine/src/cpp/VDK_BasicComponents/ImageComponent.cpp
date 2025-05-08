#include "ImageComponent.h"
#include "../VDK_UI/UIManager.h"
#include "../VDK_UI/VDK_Panel.h"
#include <OgreOverlayElement.h>

vdk_basic_components::ImageComponent::ImageComponent(const ImageComponent& other)
{
	_posX = other._posX;
	_posY = other._posY;
	_width = other._width;
	_height = other._height;

	_name = other._name;

	_material = other._material;

	_uiManager = vdk_UI::UIManager::getInstance();
	_panel = other._panel;
}

void vdk_basic_components::ImageComponent::changePos(float x, float y)
{
	_posX = x;
	_posY = y;
}

void vdk_basic_components::ImageComponent::changeSize(float width, float height)
{
	_width = width;
	_height = height;
}

void vdk_basic_components::ImageComponent::changeMaterial(std::string mat)
{
	_material = mat;
	_panel->setMaterialName(_material);
}

void vdk_basic_components::ImageComponent::awake()
{
	_uiManager = vdk_UI::UIManager::getInstance();
	_panel = _uiManager->createPanel(_name + std::to_string(getUID()));
	
	_panel->setMaterialName(_material);
	_panel->setPosition(_posX,_posY);
	_panel->setDimensions(_width, _height);	
}

void vdk_basic_components::ImageComponent::update()
{
	_panel->setPosition(_posX, _posY);
	_panel->setDimensions(_width, _height);
}

void vdk_basic_components::ImageComponent::onEnable()
{
	if(_panel != nullptr) _panel->show();
}

void vdk_basic_components::ImageComponent::onDisable()
{
	if (_panel != nullptr) _panel->hide();
}


void vdk_basic_components::ImageComponent::onDestroy()
{
	if (_panel != nullptr) {
		delete _panel;
	}
}

void vdk_basic_components::ImageComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	try
	{
		_posX = getValue<float>(map, "posX");
		_posY = getValue<float>(map, "posY");
		_width = getValue<float>(map, "width");
		_height = getValue<float>(map, "height");

		_name = getValue<std::string>(map, "name");

		_material = getValue<std::string>(map, "material");		
	}
	catch (vdk_Utils::VdkException& e)
	{
		throw;
	}
}
