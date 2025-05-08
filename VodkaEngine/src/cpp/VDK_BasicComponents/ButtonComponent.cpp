#include "ButtonComponent.h"

#include "../VDK_UI/UIManager.h"
#include "../VDK_UI/VDK_Button.h"
#include <OgreOverlayElement.h>

vdk_basic_components::ButtonComponent::ButtonComponent(const ButtonComponent& other)
{
	_posX = other._posX;
	_posY = other._posY;
	_width = other._width;
	_height = other._height;

	_name = other._name;

	_font = other._font;
	_text = other._text;
	_material = other._material;

	_uiManager = vdk_UI::UIManager::getInstance();
	_button = other._button;
}

void vdk_basic_components::ButtonComponent::changePos(float x, float y)
{
	_posX = x;
	_posY = y;
	_button->CenterText();
}

void vdk_basic_components::ButtonComponent::changeSize(float width, float height)
{
	_width = width;
	_height = height;
	_button->CenterText();
}

void vdk_basic_components::ButtonComponent::changeMaterial(std::string mat)
{
	_material = mat;
	_button->setMaterialName(_material);
}

void vdk_basic_components::ButtonComponent::changeText(std::string txt)
{
	_text = txt;	
}

void vdk_basic_components::ButtonComponent::setFont(std::string font)
{
	_font = font;
	_button->getText()->setFont(font);
}

std::list<CallbackClickeable>::iterator vdk_basic_components::ButtonComponent::registerOnClickEnterCallback(const CallbackClickeable& callback)
{
	return _button->registerOnClickEnterCallback(callback);
}

void vdk_basic_components::ButtonComponent::deRegisterOnClickEnterCallback(std::list<CallbackClickeable>::iterator callbackIt)
{
	_button->deRegisterOnClickEnterCallback(callbackIt);
}

std::list<CallbackClickeable>::iterator vdk_basic_components::ButtonComponent::registerOnClickExitCallback(const CallbackClickeable& callback)
{
	return _button->registerOnClickExitCallback(callback);
}



void vdk_basic_components::ButtonComponent::deRegisterOnClickExitCallback(std::list<CallbackClickeable>::iterator callbackIt)
{
	_button->deRegisterOnClickExitCallback(callbackIt);
}

void vdk_basic_components::ButtonComponent::awake()
{
	_uiManager = vdk_UI::UIManager::getInstance();
	_button = _uiManager->createButton(_name + std::to_string(getUID()));
	
	_button->setMaterialName(_material);
	_button->setPosition(_posX,_posY);
	_button->setDimensions(_width, _height);

	setFont(_font);
	//_button->CenterText();

}

void vdk_basic_components::ButtonComponent::update()
{
	_button->setPosition(_posX, _posY);
	_button->setDimensions(_width, _height);
	_button->getText()->setMssg(_text);
}

void vdk_basic_components::ButtonComponent::onEnable()
{
	bindInputActionToFunc("UIMouseButton", &vdk_basic_components::ButtonComponent::inputLogic, this);
	if (_button != nullptr)_button->show();
}

void vdk_basic_components::ButtonComponent::onDisable()
{
	unbindInputActionToFunc("UIMouseButton", &vdk_basic_components::ButtonComponent::inputLogic, this);
	if (_button != nullptr)_button->hide();
}

void vdk_basic_components::ButtonComponent::onDestroy()
{
	if (_button != nullptr) {
		delete _button;
		_button = nullptr;
	}
}

void vdk_basic_components::ButtonComponent::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	try
	{
		_posX = getValue<float>(map, "posX");
		_posY = getValue<float>(map, "posY");
		_width = getValue<float>(map, "width");
		_height = getValue<float>(map, "height");

		_name = getValue<std::string>(map, "name");

		_material = getValue<std::string>(map, "material");
		_font = getValue<std::string>(map, "font");
		_text = getValue<std::string>(map, "text");
	}
	catch (vdk_Utils::VdkException& e)
	{
		throw;
	}
}

void vdk_basic_components::ButtonComponent::inputLogic(const vdk_input::Action::ActionContext& context)
{
	_isHover = false;

	if (isMouseInBox(context)) {

		_isHover = true;

		if (std::get<bool>(context.pressed)){
			_isPressed = true;
			_button->OnClickEnter();    //
		}
		else if (!std::get<bool>(context.pressed))
		{
			if (_isPressed) {
				_button->OnClickExit();
				_isPressed = false;
			}
		}
	}

	if (_isPressed) {
		_button->OnClickExit();
		_isPressed = false;
	}
}

bool vdk_basic_components::ButtonComponent::isMouseInBox(const vdk_input::Action::ActionContext& context)
{
	return _button->isMouseInBox(context.mouse.x, context.mouse.y);
}