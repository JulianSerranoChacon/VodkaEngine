#include "RenderObject.h"
#include "RenderManager.h"

#include <iostream>

#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreAnimationState.h>
#include <OgreAnimationTrack.h>
#include <OgreKeyFrame.h>

#include <OgreVector.h>
#include <OgreVector3.h>
#include <OgreQuaternion.h>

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
    // Ogre::AnimationStateSet *animationStates = _OgreEnt->getAllAnimationStates();
    // if(animationStates)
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
    // transform.get() noseke noseke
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
    // cuidado con este método, xq ogre se caga encima en ocasiones
    Ogre::SceneManager *sM = _rdrManager->getSceneManager();
    _rdrManager->desubscribeRenderObject(this);

    sM->destroyEntity(_OgreEnt);
    _node->getParentSceneNode()->removeChild(_node);
    sM->destroySceneNode(_node);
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

VDK_API void RenderObject::UpdateAnimations(float deltaTime)
{
    for(auto animState : _animationStates)
    {
        if(animState.second->getEnabled())
            animState.second->addTime(deltaTime);
    }
}

VDK_API void RenderObject::AddKeyframeAnimation(std::string name, float time,
                                                std::vector<vdk_render::Keyframe> keyframes)
{
    Ogre::Animation *animation = _rdrManager->getSceneManager()->createAnimation(name, time);
    animation->setInterpolationMode(Ogre::Animation::IM_LINEAR);

    Ogre::NodeAnimationTrack *track = animation->createNodeTrack(0, _node);

    for(const Keyframe& keyframe : keyframes)
    {
        Ogre::TransformKeyFrame *frame = track->createNodeKeyFrame(keyframe.time);

        frame->setTranslate(*(keyframe.transform));
        frame->setRotation(*(keyframe.rotation));
        frame->setScale(*(keyframe.scale));
    }

    _rdrManager->getSceneManager()->createAnimationState(name);
}

Ogre::SceneNode *RenderObject::getNode()
{
    return _node;
}

} // namespace vdk_render