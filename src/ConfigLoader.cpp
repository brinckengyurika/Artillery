#include "ConfigLoader.h"
#include <iostream>
#include <fstream>

using json = nlohmann::json;

ConfigLoader::ConfigLoader(const std::string& configFilename, const std::string& behaviourFilename) :
    behaviour_config(),
    m_config(behaviour_config)    {
    m_isLoaded = false;
    if (!behaviour_config.loadFromFile(behaviourFilename))    {
        throw std::runtime_error(
            "Cannot load BehaviourConfig: " +
            behaviourFilename
        );
    }
    if (!m_config.loadFromFile(configFilename))    {
        throw std::runtime_error(
            "Cannot load Config: " +
            configFilename
        );
    }

    m_isLoaded = true;
    std::cout << "--------------------------Loaded--------------------------------" << std::endl;
}


const Config& ConfigLoader::getConfig() const {
    return m_config;
}

bool ConfigLoader::isLoaded() const {
    return m_isLoaded;
}

const BehaviourConfig& ConfigLoader::getStateConfig() const {
    return behaviour_config;
}

