#include "NodeAndMetadata.h"

NodeAndMetadata::NodeAndMetadata(const std::string& type, const std::string& name, Ogre::SceneNode* node, unsigned int status):
    node(node),
    type(type),
    name(name){
        for (int i =0 ; i < STATUSLIST ; ++i) {
            statuses[i]=0;
        }

        speed = Ogre::Vector3::ZERO;
        tensor = Ogre::Vector3::ZERO;
        rotationspeed = Ogre::Vector3::ZERO;
        altitude = 0.0f;
        weight = 0.0f;
        scrapping = 0.0f;
        reflexibility = 0.0f;
        softness = 0.0f;
        treshold_altitude = 1.0f;
}

NodeAndMetadata::~NodeAndMetadata(){
    //dtor
}



void NodeAndMetadata::setCurrentStatus(unsigned int val) {
    if (statuses[0] != val) {
        for (int i =0 ; i < STATUSLIST-1 ; ++i) {
                statuses[i+1]=statuses[i];
        }
        statuses[0] = val;
    }
}

unsigned int NodeAndMetadata::stepBackStatus() {
    for (int i =1 ; i < STATUSLIST-1 ; ++i) {
                statuses[i-1]=statuses[i];
    }
    statuses[ STATUSLIST ] = 0;
    return statuses[0];
}
