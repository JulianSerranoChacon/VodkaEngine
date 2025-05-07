#include "UIManager.h"

#include <iostream>
#include "OgreSingleton.h"
#include "OgreOverlayManager.h"
#include "OgreOverlay.h"
#include "OgreMaterial.h"
#include "OgreMaterialManager.h"
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <OgreTechnique.h>
#include "OgreTextureManager.h"
#include <OgreOverlaySystem.h> 
#include "VDK_Panel.h"
#include "VDK_Label.h"
#include "VDK_Button.h"
#include "VDK_Slider.h"


#include "../VDK_Debug/DebugMain.h"
namespace vdk_UI
{
UIManager *UIManager::_instance = nullptr;

Ogre::Overlay *UIManager::_overlay = nullptr;


VDK_API void UIManager::init(vdk_render::Window* win)
{
    if(_instance == nullptr)
    {
        _instance = new UIManager();

        getInstance()->_currentWindow = win;
         /* // Crea el OverlaySystem para la UI
        _overlaySystem = new Ogre::OverlaySystem();

        Ogre::Root *root = Ogre::Root::getSingletonPtr();
        Ogre::SceneManager *sceneManager;
        sceneManager = root->getSceneManager("SceneManagerInstance1"); //SceneManger de Ogre
        sceneManager->addRenderQueueListener(_overlaySystem);*/
        _overlay = Ogre::OverlayManager::getSingletonPtr()->create("myOverlay");

        //Para probar

        /*        
        VDK_Panel* panel;
        panel = new VDK_Panel("panel");

        panel->setPosition(0.0, 0.0);
        panel->setDimensions(0.1f, 0.1f);
        panel->setMaterialName("Shrek");

        VDK_Label *label = new VDK_Label("texto", "Hola");
        label->setPosition(0, 0);
        label->setDimensions(1, 1);
        //label->setMaterialName("Shrek");
        panel->addChild(label);

        panel->registerInOverlay(_overlay);


        VDK_Button *boton;
        boton = new VDK_Button("boton", "Haz clic aqui");
        boton->setDimensions(0.15f, 0.15f);
        boton->setPosition(0.5f, 0.5f);
        boton->setMaterialName("MinionMat");
        boton->getText()->setPosition(0.075f, 0.075f);        
        boton->registerInOverlay(_overlay);

        VDK_Slider* slider;
        slider = new VDK_Slider("mySlider",0.5f,0,1,vdk_UI::DIRECTION::UPTODOWN);
        slider->setDimensions(0.10f, 0.10f);        
        slider->setPosition(0.2f, 0.75f);
        slider->setMaterialName("MinionMat");
        slider->setFillabletMaterialName("Shrek");
        slider->registerInOverlay(_overlay);

        //*/
        _overlay->show();
    }
}

VDK_API void UIManager::close()
{
    if (_instance != nullptr) {
        getInstance()->_currentWindow = nullptr;
        _instance->deleteAllElements();
        delete _instance;
    }

}

VDK_API UIManager *UIManager::getInstance()
{
    return _instance;
}

VDK_API VDK_Panel *UIManager::createPanel(std::string name)
{
    //vdk_debug::log("\n\n\n\n\n\n\n\n\n\nA");
    VDK_Panel *panel;
    panel = new VDK_Panel(name);
    //_mPanels.push_back(panel);
    panel->registerInOverlay(_overlay);
    return panel;
}

VDK_API VDK_Label *UIManager::createLabel(std::string name, std::string mssg, std::string font)
{
    VDK_Label *label;
    
    label = new VDK_Label(name,mssg,font);
    //_mLabels.push_back(label);
    //label->registerInOverlay(_overlay);
    return label;
}

VDK_API VDK_Button *UIManager::createButton(std::string name, std::string text,
                                            std::string font)
{
    VDK_Button *button;
    button = new VDK_Button(name, text);
    //_mButtons.push_back(button);
    button->registerInOverlay(_overlay);
    return button;
}

VDK_API VDK_Slider *UIManager::createSlider(std::string name, float value, float minValue,
                                            float maxValue)
{
    VDK_Slider *slider;
    slider = new VDK_Slider(name, value, minValue, maxValue);
    //_mSliders.push_back(slider);
    slider->registerInOverlay(_overlay);
    return slider;
}

void UIManager::deleteAllElements()
{
    _overlay->clear();    
    for (VDK_Button* but : _mButtons) {
        if (but != nullptr) {
            delete but;
            but = nullptr;
        }
    }
    _mButtons.clear();
    for (VDK_Panel* pan : _mPanels) {
        if (pan != nullptr) {
            delete pan;
            pan = nullptr;
        }
    }
    _mPanels.clear();
    for (VDK_Label* lab : _mLabels) {
        if (lab != nullptr) {
            delete lab;
            lab = nullptr;
        }
    }
    _mLabels.clear();
    for (VDK_Slider* sli : _mSliders) {
        if (sli != nullptr) {
            delete sli;
            sli = nullptr;
        }
    }
    _mSliders.clear();
    
    Ogre::OverlayManager::getSingleton().destroy(_overlay);
}

} // namespace vdk_UI