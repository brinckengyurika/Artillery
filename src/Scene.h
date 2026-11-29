#pragma once
#include "MeshFactory.h"
#include "Terra/Terra.h"
#include "ModelCache.h"
#include "Config.h"


class Renderer;


class Scene {
public:
    explicit Scene(Renderer& renderer, const Config& config, ModelCache& modelCache);

    bool initialize();
//    bool createTerra();
    void update(float dt);
    void shutdown();

    Ogre::Real getTerrainHeight(const Ogre::Vector3& worldPosition) const;

private:
    Renderer& mRenderer;
    const Config& mconfig;
    ModelCache& modelCache;
    MeshFactory mMeshFactory;

    Ogre::Terra *mTerra = nullptr;

    bool createLight();
    bool createObjects();
    bool createObjectsNew(int sceneindex);
    bool createTerra(int sceneindex);
};
