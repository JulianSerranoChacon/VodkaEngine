#include "RenderObject.h"
#include "VDK_Render/RenderManager.h"

#include <iostream>

#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreAnimationState.h>
#include <OgreAnimationTrack.h>
#include <OgreKeyFrame.h>
#include <OgreMeshManager.h>

#include <VDK_Utils/Vektor.h>
#include <VDK_Utils/Katernion.h>
#include <VDK_EC/Transform.h>


#include <VDK_EC/Scene.h>
#include<VDK_Utils/VDK_Time.h>
#include<VDK_Utils/VdkException.h>
#include <VDK_Debug/DebugMain.h>

#include <OgreMaterialManager.h>


namespace vdk_basic_components
{


void RenderObject::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    try
    {
        _meshName = getValue<std::string>(map, "mesh");

        // Iterar sobre todos los grupos de recursos registrados para comprobar que existe el mesh
        Ogre::ResourceGroupManager& rgm = Ogre::ResourceGroupManager::getSingleton();
        const auto& grupos = rgm.getResourceGroups();
        bool exists = false;
        for (const auto& grupo : grupos) {
            if (rgm.resourceExists(grupo, _meshName)) {
                exists = true;
            }
        }
        if (!exists)
            throw vdk_Utils::VdkException(("Error al crear renderObject, mesh " + _meshName + " en "+getGameObject()->getName() + " no encontrado").c_str());


        auto iterator = map.find("material");
        if (iterator != map.end())
        {
            _materialName = iterator->second.getCastedBasicValue<std::string>();
        }
	}
    catch (vdk_Utils::VdkException& e)
    {
        throw;
    }    
}


void RenderObject::start()
{
    
}

void RenderObject::update()
{
    //posiblemente lanzar una excepcion aqui
    if (_transform != nullptr)
    {
		Ogre::Vector3 posVec = vdk_render::RenderManager::vektorToOgre(_transform->getAbsolutePosition());
		_node->setPosition(posVec.x, posVec.y, posVec.z);
        
        // al parecer pasandole a pelo peta, asi no peta
        Ogre::Vector3 scaleVec = vdk_render::RenderManager::vektorToOgre(_transform->getAbsoluteScale());
		_node->setScale(scaleVec.x, scaleVec.y, scaleVec.z);
        
        //settear la rotacion
        Ogre::Quaternion rotationQuat = vdk_render::RenderManager::katernionToOgre(_transform->getAbsoluteRotation());
		_node->setOrientation(rotationQuat);
        
    }

    double deltaTime = vdk_Utils::Time::getInstance()->getDeltaTime(); // operacion de conseguir el deltatime
    UpdateAnimations(deltaTime);
    
}

void RenderObject::awake()
{
    try
    {
        if (vdk_render::RenderManager::getInstance() != nullptr)
        {
            _rdrManager = vdk_render::RenderManager::getInstance();
            Ogre::SceneManager* sM = _rdrManager->getSceneManager();

            // cargamos la malla si no está en memoria, si no existe, excepcion
            if (!Ogre::MeshManager::getSingleton().resourceExists(_meshName))
            {
                try
                {
                    Ogre::MeshManager::getSingleton().load(_meshName, "General");
                }
                catch (const Ogre::Exception& e)
                {
                    throw vdk_Utils::VdkException(e.getDescription().c_str());
                }
            }

            _OgreEnt = sM->createEntity(_meshName);
            _node = sM->getRootSceneNode()->createChildSceneNode();
            _node->attachObject(_OgreEnt);

            _transform = getGameObject()->getComponent<vdk_EC::Transform>();
            assert(_transform && "Los render Object deben tener transform");


            Ogre::Vector3 posVec = vdk_render::RenderManager::vektorToOgre(_transform->getAbsolutePosition());
            _node->setPosition(posVec.x, posVec.y, posVec.z);

            Ogre::Vector3 scaleVec = vdk_render::RenderManager::vektorToOgre(_transform->getAbsoluteScale());
            _node->setScale(scaleVec.x, scaleVec.y, scaleVec.z);

            _node->setOrientation(
                vdk_render::RenderManager::katernionToOgre(_transform->getAbsoluteRotation()));
        }

        if (Ogre::MaterialManager::getSingleton().resourceExists(_materialName))
            _OgreEnt->setMaterialName(_materialName);
        else
            vdk_debug::warning("material no asignado/encontrado, asignando material por defecto de la mesh");

        _node->setVisible(getGameObject()->isActive() && getGameObject()->isActiveInHierarchy());
    }
    catch (Ogre::Exception e)
    {
        throw vdk_Utils::VdkException(("error creando el renderObject. La excepci�n de Ogre dice:", e.getDescription()).c_str());
    }
    catch (vdk_Utils::VdkException& e)
    {
        throw;
    }
}

void RenderObject::onEnable()
{
    _node->setVisible(true);
}

void RenderObject::onDisable()
{
    if(_node != nullptr) _node->setVisible(false);
}

void RenderObject::onDestroy()
{
    // cuidado con este metodo, xq ogre se caga encima en ocasiones
    if(_rdrManager != nullptr)
    {
        Ogre::SceneManager *sM = _rdrManager->getSceneManager();
        if(_OgreEnt)
            sM->destroyEntity(_OgreEnt);
        if (_node) {
            _node->getParentSceneNode()->removeChild(_node);
            sM->destroySceneNode(_node);
        }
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

VDK_API void RenderObject::PauseAnimation(std::string animationName) 
{
    auto it = _animationStates.find(animationName);
    if (it != _animationStates.end())
        it->second->setEnabled(false);
}

VDK_API void RenderObject::StopAnimation(std::string animationName)
{
    auto it = _animationStates.find(animationName);
    if (it != _animationStates.end()) {
        it->second->setEnabled(false);
        it->second->setTimePosition(0);
    }
}

void RenderObject::SetMaterial(std::string material)
{
    _OgreEnt->setMaterialName(material);
    _materialName = material;
}

VDK_API void RenderObject::changeMesh(std::string mesh)
{
    if (Ogre::ResourceGroupManager::getSingleton().resourceExistsInAnyGroup(mesh))
    {
        Ogre::SceneManager* sM = _rdrManager->getSceneManager();
        _node->detachObject(_OgreEnt);
        sM->destroyEntity(_OgreEnt);

        _OgreEnt = sM->createEntity(mesh);
        _node->attachObject(_OgreEnt);
    }
    else
    {
            vdk_debug::warning("malla con nombre: " + mesh + " no encontrada para el cambio de malla");
    }
        
    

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
        frame->setRotation(vdk_render::RenderManager::katernionToOgre(*(keyframe.rotation)));
        frame->setScale((vdk_render::RenderManager::vektorToOgre(*(keyframe.scale))));
    }

    _rdrManager->getSceneManager()->createAnimationState(name);
}


} 