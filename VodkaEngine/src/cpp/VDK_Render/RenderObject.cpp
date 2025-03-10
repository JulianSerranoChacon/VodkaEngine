#include "RenderObject.h"
#include "RenderManager.h"
#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreAnimationState.h>
#include <iostream>

namespace vdk_render
{
RenderObject::RenderObject(std::string name)
{
    _rdrManager = vdk_render::RenderManager::getInstance();
    Ogre::SceneManager *sM = _rdrManager->getSceneManager();

    _OgreEnt = sM->createEntity(name);
    _node = sM->getRootSceneNode()->createChildSceneNode();
    _node->attachObject(_OgreEnt);

    // suscribir al vector de updates
    _rdrManager->subscribeRenderObject(this);

    //_node->showBoundingBox(true);
    //Ogre::AnimationStateSet *animationStates = _OgreEnt->getAllAnimationStates();
    //if(animationStates)
    //{
    //    // Obtener el iterador de las animaciones
    //    Ogre::AnimationStateIterator it = animationStates->getAnimationStateIterator();

    //    while(it.hasMoreElements())
    //    {
    //        Ogre::AnimationState *animState = it.getNext();
    //        std::cout << "Animación disponible: " << animState->getAnimationName() << std::endl;
    //    }
    //}
}

VDK_API void RenderObject::Update(float deltaTime)
{
    UpdateAnimations(deltaTime);
    //transform.get() noseke noseke
}

VDK_API void RenderObject::setScale(float x, float y, float z)
{
    _node->setScale(x, y, z);
}

VDK_API void RenderObject::setPos(float x, float y, float z)
{
    _node->setPosition(x, y, z);
}

VDK_API void RenderObject::pitch(float a)
{
    _node->rotate(Ogre::Vector3::UNIT_X, Ogre::Degree(a));
}

RenderObject::~RenderObject()
{
    //cuidado con este método, xq ogre se caga encima en ocasiones
    Ogre::SceneManager *sM = _rdrManager->getSceneManager();
    _rdrManager->desubscribeRenderObject(this);

    sM->destroyEntity(_OgreEnt);
    _node->getParentSceneNode()->removeChild(_node);
    sM->destroySceneNode(_node);
}

VDK_API void RenderObject::PlayAnimation(std::string animationName, bool loop)
{
    _animationState = _OgreEnt->getAnimationState(animationName);
    _animationState->setEnabled(true);
    _animationState->setLoop(loop);
}

VDK_API void RenderObject::StopAnimation(std::string animationName)
{
    _animationState = _OgreEnt->getAnimationState(animationName);
    if(_animationState != nullptr)
        _animationState->setEnabled(false);
}

VDK_API void RenderObject::UpdateAnimations(float deltaTime)
{
    if(_animationState != nullptr)
        _animationState->addTime(deltaTime);
}

}