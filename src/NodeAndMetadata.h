#pragma once

#include <array>
#include <string>
#include <cstddef>
#include <OgreSceneNode.h>
#include <array>
#include <unordered_map>
#include <OgreVector3.h>


constexpr std::size_t STATUSLIST = 10;

class NodeAndMetadata
{
public:
//    NodeAndMetadata() = default;
    NodeAndMetadata(const std::string& type, const std::string& name, Ogre::SceneNode* node, unsigned int status);
    ~NodeAndMetadata();
    void setCurrentStatus(unsigned int val);
    unsigned int stepBackStatus();

    Ogre::SceneNode* node = nullptr;

    //std::array<std::string, STATUSLIST> strings{};
    std::array<unsigned int, STATUSLIST> statuses{};
    std::unordered_map<std::string, float> tmpvars;

    std::string getType() {return type;};
    std::string getName() {return name;};
    Ogre::Vector3& getSpeed() {return speed;};
    Ogre::Vector3& getTensor(){return tensor;};
    Ogre::Vector3& getRotationSpeed(){return rotationspeed;};
    float& getAltitude() {return altitude;};
    float& getWeight() {return weight;};
    float& getScrapping() {return scrapping;};
    float& getReflexibilty() {return reflexibility;};
    float& getSoftness() {return softness;};
    float& getTresholdAltitude() {return treshold_altitude;};


    void setSpeed(Ogre::Vector3 new_speed) {speed = new_speed ; return;};
    void setTensor(Ogre::Vector3 new_tensor){tensor = new_tensor; return;};
    void setRotationSpeed(Ogre::Vector3 new_rotationspeed){rotationspeed = new_rotationspeed; return;};
    void setAltitude(float new_altitude) {altitude=new_altitude ; return;};
    void setWeight(float new_weight) {weight=new_weight ; return;};
    void setScrapping(float new_scrapping) {scrapping = new_scrapping; return;};
    void setReflexibilty(float new_reflexibility) {reflexibility = new_reflexibility; return;};
    void setSoftness(float new_softness) {softness = new_softness ; return;};
    void setTresholdAltitude(float new_treshold_altitude) {treshold_altitude = new_treshold_altitude; return;};


    unsigned int getCurrentStatus() const {return statuses[0];}

    private:
        std::string type;
        std::string name;
        Ogre::Vector3 speed;
        Ogre::Vector3 tensor;
        Ogre::Vector3 rotationspeed;
        float altitude;
        float treshold_altitude;
        float weight;
        float scrapping;
        float reflexibility;
        float softness;
};
