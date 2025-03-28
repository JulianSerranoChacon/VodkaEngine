#include "RenderObject.h"
#include "VDK_Render/RenderManager.h"

#include <iostream>

#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreAnimationState.h>
#include <OgreAnimationTrack.h>
#include <OgreKeyFrame.h>


#include <VDK_Utils/Vektor.h>
#include <VDK_Utils/Katernion.h>
#include <VDK_EC/Transform.h>


#include <VDK_EC/Scene.h>
#include<VDK_Utils/VDK_Time.h>


namespace vdk_basic_components
{

void RenderObject::start()
{
    if(vdk_render::RenderManager::getInstance() != nullptr)
    {
        _rdrManager = vdk_render::RenderManager::getInstance();
        Ogre::SceneManager *sM = _rdrManager->getSceneManager();

        _OgreEnt = sM->createEntity(_meshName);
        _node = sM->getRootSceneNode()->createChildSceneNode();
        _node->attachObject(_OgreEnt);

        _transform = getGameObject()->getComponent<vdk_EC::Transform>();
        if(_transform == nullptr)
        {
            // lanzar excepcion o algo por favor
        }
    }
    // aqui lanzar una exceptcion aqui tmbn probablemente
}

void RenderObject::update()
{
    //posiblemente lanzar una excepcion aqui
    if (_transform != nullptr)
    {
        _node->setPosition(vdk_render::RenderManager::vektorToOgre( _transform->getAbsolutePosition()));
        _node->setScale(vdk_render::RenderManager::vektorToOgre(_transform->getAbsoluteScale()));
        _node->setOrientation(vdk_render::RenderManager::katernionToOgre(_transform->getAbsoluteRotation()));
    }

    float deltaTime = vdk_Utils::Time::getDeltaTime(); // operacion de conseguir el deltatime
    UpdateAnimations(deltaTime);
    
}

void RenderObject::onEnable()
{
    _node->setVisible(true);
}

void RenderObject::onDisable()
{
    _node->setVisible(false);
}

void RenderObject::onDestroy()
{
    // cuidado con este metodo, xq ogre se caga encima en ocasiones
    if(_rdrManager != nullptr)
    {
        Ogre::SceneManager *sM = _rdrManager->getSceneManager();

        sM->destroyEntity(_OgreEnt);
        _node->getParentSceneNode()->removeChild(_node);
        sM->destroySceneNode(_node);
    }
    //si no hay instancia pues excepcion supongo
}


VDK_API void RenderObject::PlayAnimation(std::string animationName, bool loop)
{
    auto it = _animationStates.find(animationName);
    // no esta la anim, buscar en entidad y en escena y añadir
    Ogre::AnimationState *animationState = nullptr;
    if(it == _animationStates.end())
    {
        if(_OgreEnt->hasAnimationState(animationName))
            animationState = _OgreEnt->getAnimationState(animationName);
        else if(_rdrManager->getSceneManager()->hasAnimationState(animationName))
            animationState = _rdrManager->getSceneManager()->getAnimationState(animationName);

        if(animationState != nullptr)
        {
            _animationStates.emplace(animationName, animationState);
            auto it = _animationStates.find(animationName);
        }

    } else
        animationState = it->second;

    if(animationState != nullptr)
    {
        animationState->setEnabled(true);
        animationState->setLoop(loop);
    }
}

VDK_API void RenderObject::StopAnimation(std::string animationName)
{
    auto it = _animationStates.find(animationName);
    if(it != _animationStates.end())
        it->second->setEnabled(false);
}

void RenderObject::UpdateAnimations(float deltaTime)
{
    for(auto animState : _animationStates)
    {
        if(animState.second->getEnabled())
            animState.second->addTime(deltaTime);
    }
}

VDK_API void RenderObject::AddKeyframeAnimation(std::string name, float time,
                                                std::vector<vdk_basic_components::Keyframe> keyframes)
{
    Ogre::Animation *animation = _rdrManager->getSceneManager()->createAnimation(name, time);
    animation->setInterpolationMode(Ogre::Animation::IM_LINEAR);

    Ogre::NodeAnimationTrack *track = animation->createNodeTrack(0, _node);

    for(const Keyframe& keyframe : keyframes)
    {
        Ogre::TransformKeyFrame *frame = track->createNodeKeyFrame(keyframe.time);

        frame->setTranslate((vdk_render::RenderManager::vektorToOgre(*(keyframe.position))));
        frame->setRotation(vdk_render::RenderManager::katernionToOgre (*(keyframe.rotation)));
        frame->setScale((vdk_render::RenderManager::vektorToOgre(*(keyframe.scale))));
    }

    _rdrManager->getSceneManager()->createAnimationState(name);
}


} 