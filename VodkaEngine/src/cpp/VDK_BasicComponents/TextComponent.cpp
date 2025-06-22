#include "TextComponent.h"
#include "VDK_UI/UIManager.h"
#include "VDK_UI/VDK_Label.h"
#include <OgreOverlayElement.h>
#include <VDK_UI/VDK_Panel.h>

vdk_basic_components::TextComponent::TextComponent(const TextComponent& other)
{
	_posX = other._posX;
	_posY = other._posY;
	_width = other._width;
	_height = other._height;

	_name = other._name;

	_font = other._font;
	_text = other._text;

	_uiManager = vdk_UI::UIManager::getInstance();
	_label = other._label;
	_panel = other._panel;
}

void vdk_basic_components::TextComponent::changePos(float x, float y)
{
	_posX = x;
	_posY = y;
	_panel->setPosition(_posX, _posY);
}

void vdk_basic_components::TextComponent::changeSize(float width, float height)
{
	_width = width;
	_height = height;
	_panel->setDimensions(_width,_height);
}

void vdk_basic_components::TextComponent::setFont(std::string font)
{
	_font = font;
	_label->setFont(_font);
}

void vdk_basic_components::TextComponent::changeText(std::string txt)
{
	_text = txt;
	_label->setMssg(_text);
}

void vdk_basic_components::TextComponent::awake()
{

	_uiManager = vdk_UI::UIManager::getInstance();
	_label = _uiManager->createLabel(_name + std::to_string(getUID()));
	_panel = _uiManager->createPanel(_name + "Panel" + std::to_string(getUID()));
	_panel->addChild(_label);
	
	_label->setFont(_font);
	_label->setPosition(0,0);
	_label->setDimensions(1, 1);

	_panel->setPosition(_posX, _posY);
	_panel->setDimensions(_width, _height);
}

void vdk_basic_components::TextComponent::update()
{
	_panel->setPosition(_posX, _posY);
	_panel->setDimensions(_width, _height);
}

void vdk_basic_components::TextComponent::onDestroy()
{	
	if(_panel != nullptr)
		delete _panel;
	_panel = nullptr;

	if (_label != nullptr)
		delete _label;
	_label = nullptr;	
}

void vdk_basic_components::TextComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	try
	{
		_posX = getValue<float>(map, "posX");
		_posY = getValue<float>(map, "posY");
		_width = getValue<float>(map, "width");
		_height = getValue<float>(map, "height");

		_name = getValue<std::string>(map, "name");

		_font = getValue<std::string>(map, "font");
		_text = getValue<std::string>(map, "text");
	}
	catch (vdk_Utils::VdkException e)
	{
		throw;
	}
}
