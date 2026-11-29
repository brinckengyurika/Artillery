#pragma once
#include "Config.h"
#include "Renderer.h"
#include "ModelCache.h"
#include <OgreFrameListener.h>
#include "BehaviourConfig.h"

#define BUILDING_STALL 0
#define BUILDING_INICIALIZED 1
#define BUILDING_FALL 2
#define BUILDING_RAISE 3


class Engine : public Ogre::FrameListener {
    public:
        Engine(     const Config& config_arg,
                    ModelCache& modelCache_arg    );

        bool initialize();
        void run();
        void shutdown();

        bool frameStarted(
            const Ogre::FrameEvent& evt) override;

        bool frameRenderingQueued(
            const Ogre::FrameEvent& evt) override;

        bool frameEnded(
            const Ogre::FrameEvent& evt) override;




    private:
        const Config& config;
        ModelCache& mModelCache;
        Renderer mRenderer;

        void update();
        void makeTransitions();

        float deltaTime = 0.0f;
        float TerrainAltitudeAtObjectPosition( NodeAndMetadata* node );
        float ObjectAltitudeFromTerrain( NodeAndMetadata* node ) ;
        void  makeTransitionsForBuildings( NodeAndMetadata* node ) ;
};
