#ifndef CONFIG_LOADER_H
#define CONFIG_LOADER_H

#include <string>
#include <vector>
#include <array>
#include <nlohmann/json.hpp>
#include "Config.h"
#include "BehaviourConfig.h"

// Konfigurációs adatstruktúrák




// Fő betöltő osztály
class ConfigLoader {
public:
    // A konstruktor megkapja a fájlnevet és automatikusan betölti
    explicit ConfigLoader(const std::string& configFilename, const std::string& behaviourFilename);

    // Referenciát ad a belső Config objektumra
    const Config& getConfig() const;

    // Ellenőrizhető, hogy sikeres volt-e a betöltés
    bool isLoaded() const;

    const BehaviourConfig& getStateConfig() const;
    bool loadBehaviourFromFile(const std::string& filename);

private:
    Config m_config;
    BehaviourConfig behaviour_config;
    bool m_isLoaded{false};
};

#endif // CONFIG_LOADER_H
