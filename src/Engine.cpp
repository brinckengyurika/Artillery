#include "Engine.h"

#include <iostream>
#include "NodeIdentifier.h"

Engine::Engine(
    const Config& config_arg,
    ModelCache& modelCache_arg
)
    : config(config_arg),
      mModelCache(modelCache_arg),
      mRenderer(config, mModelCache) {
    std::cout << "Engine ModelCache: "
              << &mModelCache << std::endl;
    std::cout << "Engine ModelCache argument: " << &modelCache_arg << std::endl;

    std::cout << "Engine ModelCache member:   " << &mModelCache << std::endl;
}

bool Engine::initialize() {
    std::cout << "Engine initialize()" << std::endl;

    deltaTime = 0.0f;

    if (!mRenderer.initialize()) {
        return false;
    }

    // FrameListener regisztrálása
    mRenderer.getRoot()->addFrameListener(this);

    return true;
}
void Engine::run() {
    std::cout << "Engine run()" << std::endl;

    while (true) {
        if (!mRenderer.renderFrame()) {
            break;
        }
    }

    std::cout << "Engine run() ended" << std::endl;
}
void Engine::shutdown() {
    std::cout << "Engine shutdown()" << std::endl;

    Ogre::Root* root = mRenderer.getRoot();

    if (root != nullptr) {
        root->removeFrameListener(this);
    }

    mRenderer.shutdown();
}

bool Engine::frameStarted(const Ogre::FrameEvent& evt) {
    // OGRE által számított frame delta time
    deltaTime = evt.timeSinceLastFrame;
    update();
//    makeTransitions();
    // Játéklogika, objektummozgatás
    return true;
}

bool Engine::frameRenderingQueued(const Ogre::FrameEvent& evt) {
    // A rendereléshez kapcsolódó műveletek
    // például frame-enkénti eseménykezelés

    return true;
}

bool Engine::frameEnded(const Ogre::FrameEvent& evt) {

    // Frame végi műveletek
    // például statisztikák, profiling

    return true;
}

void Engine::update() {
    // Objektumok mozgatása
    std::cout << "update " << std::endl;
    makeTransitions();
    std::cout << "makeTransitions " << std::endl;
    // Fizika

    // Ütközésvizsgálat

    // Behaviour Engine

    // Státuszátmenetek kiértékelése
}
void Engine::makeTransitions() {
    NodeMetadataStorage* nonstatics =        mModelCache.getNonStaticStorage();
    NodeIdentifierList identifiers =        nonstatics->getIdentifiers();
//    const BehaviourConfig& behaviour =        config.getBehaviourConfig();
    std::vector<const StateTransition*> transitions;
    NodeAndMetadata* node;
    for (NodeIdentifier& identifier : identifiers)    {
        node = nonstatics->get(   identifier.getType(), identifier.getName() );
        std::cout << node->getName() << std::endl;
        if (node != nullptr) {
            if (identifier.getType() == "building") {
                makeTransitionsForBuildings(node);
            }
        }
    }
}


float Engine::TerrainAltitudeAtObjectPosition(NodeAndMetadata* node ) {
    float altitude;
    Ogre::Vector3 worldPosition = node->node->_getDerivedPosition();
    std::cout << "Terrain Position: "
              << worldPosition.x << ", "
              << worldPosition.y << ", "
              << worldPosition.z << std::endl;
    return mRenderer.getScene().getTerrainHeight(worldPosition);
}


float Engine::ObjectAltitudeFromTerrain(NodeAndMetadata* node ) {
    float altitude;
    Ogre::Vector3 worldPosition = node->node->_getDerivedPosition();
    std::cout << "World position: "
              << worldPosition.x << ", "
              << worldPosition.y << ", "
              << worldPosition.z << std::endl;
    Ogre::Real terrainHeight = mRenderer.getScene().getTerrainHeight(worldPosition);
    altitude = worldPosition.y - terrainHeight;
    std::cout << "Terrain height: " << terrainHeight << std::endl;
    std::cout << "Height above ground: " << altitude << std::endl;
    node->setAltitude(altitude);
    return altitude;
}

void Engine::makeTransitionsForBuildings(NodeAndMetadata* node ) {
    unsigned int currenstatus = node->getCurrentStatus();
    float altitude;
    std::cout << "makeTransitionsForBuildings" << std::endl;
    switch (currenstatus) {
    case BUILDING_STALL:
        std::cout << "Static" << std::endl;
        break;
    case BUILDING_INICIALIZED: {
        std::cout << "INICIALIZED" << std::endl;
        altitude = ObjectAltitudeFromTerrain(node);
        if (altitude > node->getTresholdAltitude()) {
            node->setCurrentStatus(BUILDING_FALL);
            Ogre::Vector3 speed = node->getSpeed();
            speed.y = 0.0;
            node->setSpeed(speed);
            break;
        }
        if (altitude < node->getTresholdAltitude()) {
            node->setCurrentStatus(BUILDING_RAISE);
            Ogre::Vector3 speed = node->getSpeed();
            speed.y = 0.0;
            node->setSpeed(speed);
            break;
        }
        node->setCurrentStatus(BUILDING_STALL);
        Ogre::Vector3 speed = node->getSpeed();
        speed.y = 0.0;
        node->setSpeed(speed);
        break;
    }
    case BUILDING_FALL: {
        std::cout << "Moving FALL" << std::endl;
        altitude = ObjectAltitudeFromTerrain(node);
        if (altitude < node->getTresholdAltitude()) {
            node->setCurrentStatus(BUILDING_STALL);
            Ogre::Vector3 speed = node->getSpeed();
            speed.y = 0.0;
            node->setSpeed(speed);
            Ogre::Vector3 worldPosition = node->node->_getDerivedPosition();
            worldPosition.y = TerrainAltitudeAtObjectPosition(node);
            node->node->setPosition(worldPosition);
            break;
        }
        break;
    }
    case BUILDING_RAISE: {
        std::cout << "Moving RAISE" << std::endl;
        altitude = ObjectAltitudeFromTerrain(node);
        if (altitude > node->getTresholdAltitude()) {
            node->setCurrentStatus(BUILDING_STALL);
            Ogre::Vector3 speed = node->getSpeed();
            speed.y = 0.0;
            node->setSpeed(speed);
            Ogre::Vector3 worldPosition = node->node->_getDerivedPosition();
            worldPosition.y = TerrainAltitudeAtObjectPosition(node);
            node->node->setPosition(worldPosition);
            break;
        }
        break;
    }
    }

    return;
}
