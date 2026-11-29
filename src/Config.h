#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <filesystem>
#include <array>
#include "BehaviourConfig.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using Vec3 = std::array<float, 3>;

// --- 1. LIGHT CLASS ---
class LightConfig {
private:
    std::string m_name;
    Vec3 m_position{0.0f, 0.0f, 0.0f};
    Vec3 m_direction{0.0f, 0.0f, 0.0f};
    std::string m_type;
    Vec3 m_color{255.0f, 255.0f, 255.0f};
    Vec3 m_specularcolor{1.0f, 1.0f, 1.0f};

public:
    LightConfig() = default;

    const std::string& getName() const { return m_name; }
    const Vec3& getPosition() const { return m_position; }
    const Vec3& getDirection() const { return m_direction; }
    const std::string& getType() const { return m_type; }
    const Vec3& getColor() const { return m_color; }
    const Vec3& getSpecularColor() const { return m_specularcolor; }

    friend void from_json(const nlohmann::json& j, LightConfig& item) {
        j.at("name").get_to(item.m_name);
        j.at("position").get_to(item.m_position);
        j.at("direction").get_to(item.m_direction);
        j.at("type").get_to(item.m_type);
        j.at("color").get_to(item.m_color);
        j.at("specularcolor").get_to(item.m_specularcolor);
    }
};

// --- 2. CAMERA CLASS ---
class CameraConfig {
private:
    std::string m_name;
    Vec3 m_position{0.0f, 0.0f, 0.0f};
    Vec3 m_lookAt{0.0f, 0.0f, 0.0f};
    float m_nearClip{0.1f};
    float m_farClip{1000.0f};

public:
    CameraConfig() = default;

    const std::string& getName() const { return m_name; }
    const Vec3& getPosition() const { return m_position; }
    const Vec3& getLookAt() const { return m_lookAt; }
    float getNearClip() const { return m_nearClip; }
    float getFarClip() const { return m_farClip; }

    friend void from_json(const nlohmann::json& j, CameraConfig& item) {
        j.at("name").get_to(item.m_name);
        j.at("position").get_to(item.m_position);
        j.at("look_at").get_to(item.m_lookAt);
        j.at("near_clip").get_to(item.m_nearClip);
        j.at("far_clip").get_to(item.m_farClip);
    }
};

// --- 3. TERRAIN CLASS ---
class TerrainConfig {
private:
    std::string m_name;
    std::string m_heightmap;
    Vec3 m_position{0.0f, 0.0f, 0.0f};
    Vec3 m_size{1.0f, 1.0f, 1.0f};

public:
    TerrainConfig() = default;

    const std::string& getName() const { return m_name; }
    const std::string& getHeightmap() const { return m_heightmap; }
    const Vec3& getPosition() const { return m_position; }
    const Vec3& getSize() const { return m_size; }

    friend void from_json(const nlohmann::json& j, TerrainConfig& item) {
        j.at("name").get_to(item.m_name);
        j.at("heightmap").get_to(item.m_heightmap);
        j.at("position").get_to(item.m_position);
        j.at("size").get_to(item.m_size);
    }
};

// --- 4. MODEL ASSET CLASS ---
class ModelAssetConfig {
private:
    std::string m_name;
    std::string m_modelPath;

public:
    ModelAssetConfig() = default;

    const std::string& getName() const { return m_name; }
    const std::string& getModelPath() const { return m_modelPath; }
    friend void from_json(const nlohmann::json& j, ModelAssetConfig& item) {
        j.at("name").get_to(item.m_name);
        j.at("model").get_to(item.m_modelPath);
    }
};

// --- 5. SCENE INSTANCE CLASSES ---
class SceneModelInstance {
private:
    std::string m_name;
    std::string m_modelName;
    std::string m_type;
    float m_treshold_altitude;
    Vec3 m_scale{1.0f, 1.0f, 1.0f};
    Vec3 m_position{0.0f, 0.0f, 0.0f};
    Vec3 m_rotation{0.0f, 0.0f, 0.0f};

public:
    SceneModelInstance() = default;

    const std::string& getName() const { return m_name; }
    const std::string& getModelName() const { return m_modelName; }
    const std::string& getType() const { return m_type; }
    const Vec3& getScale() const { return m_scale; }
    const Vec3& getPosition() const { return m_position; }
    const Vec3& getRotation() const { return m_rotation; }
    const float& getTresholdAltitude() const { return m_treshold_altitude;}

    friend void from_json(const nlohmann::json& j, SceneModelInstance& item) {
        j.at("name").get_to(item.m_name);
        j.at("modelname").get_to(item.m_modelName);
        item.m_type = j.value("type", std::string("unknown"));
//        j.at("type").get_to(item.m_type);
        j.at("scale").get_to(item.m_scale);
        j.at("position").get_to(item.m_position);
        j.at("rotation").get_to(item.m_rotation);
        j.at("treshold_altitude").get_to(item.m_treshold_altitude);
    }
};

class SceneCameraInstance {
private:
    std::string m_name;
    std::string m_cameraName;

public:
    SceneCameraInstance() = default;

    const std::string& getName() const { return m_name; }
    const std::string& getCameraName() const { return m_cameraName; }

    friend void from_json(const nlohmann::json& j, SceneCameraInstance& item) {
        j.at("name").get_to(item.m_name);
        j.at("cameraname").get_to(item.m_cameraName);
    }
};

class SceneLightInstance {
private:
    std::string m_name;
    std::string m_lightName;

public:
    SceneLightInstance() = default;

    const std::string& getName() const { return m_name; }
    const std::string& getLightName() const { return m_lightName; }

    friend void from_json(const nlohmann::json& j, SceneLightInstance& item) {
        j.at("name").get_to(item.m_name);
        j.at("lightname").get_to(item.m_lightName);
    }
};

// --- 6. SCENE CLASS ---
class SceneConfig {
private:
    std::string m_name;
    std::vector<SceneModelInstance> m_models;
    std::vector<SceneCameraInstance> m_cameras;
    std::vector<SceneLightInstance> m_lights;
    std::string m_terrain;


public:
    SceneConfig() = default;

    const std::string& getName() const { return m_name; }
    const std::vector<SceneModelInstance>& getModels() const { return m_models; }
    const std::vector<SceneCameraInstance>& getCameras() const { return m_cameras; }
    const std::vector<SceneLightInstance>& getLights() const { return m_lights; }
    const std::string& getTerrain() const { return m_terrain; }

    friend void from_json(const nlohmann::json& j, SceneConfig& item) {
        j.at("name").get_to(item.m_name);
        j.at("models").get_to(item.m_models);
        j.at("cameras").get_to(item.m_cameras);
        j.at("lights").get_to(item.m_lights);
        j.at("terrain").get_to(item.m_terrain);

    }


};

// --- 7. WINDOW CONFIG CLASS ---
class WindowConfig {
private:
    std::string m_resolution;
    std::string m_vsync;
    std::string m_fullscreen;

public:
    WindowConfig() = default;

    const std::string& getResolution() const { return m_resolution; }
    bool isVsyncEnabled() const { return m_vsync == "Yes" || m_vsync == "true"; }
    bool isFullscreen() const { return m_fullscreen == "Yes" || m_fullscreen == "true"; }

    friend void from_json(const nlohmann::json& j, WindowConfig& item) {
        j.at("resolution").get_to(item.m_resolution);
        j.at("vsync").get_to(item.m_vsync);
        j.at("fullscreen").get_to(item.m_fullscreen);
    }
};

// --- 8. ROOT APP CONFIG CLASS ---
class Config {
private:
    std::vector<LightConfig> m_lights;
    std::vector<CameraConfig> m_cameras;
    std::vector<TerrainConfig> m_terrains;
    std::vector<ModelAssetConfig> m_models;
    std::vector<SceneConfig> m_scenes;
    WindowConfig m_window;
    std::map<std::string, std::vector<unsigned char>> m_binaryFiles;
    BehaviourConfig& behaviour_config;

public:

    explicit Config(BehaviourConfig& behaviour_conf)
        : behaviour_config(behaviour_conf)
    {
    }
    Config& operator=(const Config&) = delete;
    Config& operator=(Config&&) = delete;

    const std::vector<LightConfig>& getLights() const { return m_lights; }
    const std::vector<CameraConfig>& getCameras() const { return m_cameras; }
    const std::vector<TerrainConfig>& getTerrains() const { return m_terrains; }
    const std::vector<ModelAssetConfig>& getModels() const { return m_models; }
    const std::vector<SceneConfig>& getScenes() const { return m_scenes; }
    const WindowConfig& getWindow() const { return m_window; }


    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);

        if (!file.is_open())
        {
            std::cerr << "Hiba: Nem sikerült megnyitni a "
                      << filename << " fájlt!\n";
            return false;
        }

        try{
            nlohmann::json j;
            file >> j;

            m_lights =
                j.at("lights").get<std::vector<LightConfig>>();

            m_cameras =
                j.at("cameras").get<std::vector<CameraConfig>>();

            m_terrains =
                j.at("terrains").get<std::vector<TerrainConfig>>();

            m_models =
                j.at("models").get<std::vector<ModelAssetConfig>>();

            m_scenes =
                j.at("scenes").get<std::vector<SceneConfig>>();

            m_window =
                j.at("window").get<WindowConfig>();

            for (const auto& model : m_models) {
                std::cout
                    << "Cacheba betoltendo object: "
                    << model.getName() << '\n';

                std::cout
                    << "Cacheba betoltendo object filenameja: "
                    << model.getModelPath() << '\n';

                if (!loadBinaryFile(
                        model.getModelPath(),
                        model.getName())) {
                        std::cerr << "Nem sikerult betolteni: " << model.getModelPath() << '\n';
                        return false;
                }
            }
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Config betoltesi hiba: " << e.what() << '\n';
            return false;
        }
        return true;
    }


    bool loadBinaryFile(const std::string& filename, const std::string& objectname){
        std::ifstream file(filename, std::ios::binary | std::ios::ate);

        if (!file)
            return false;

        const std::streamsize size = file.tellg();

        if (size < 0)
            return false;

        file.seekg(0, std::ios::beg);

        std::vector<unsigned char> data(
            static_cast<size_t>(size)
        );

        if (!file.read(
                reinterpret_cast<char*>(data.data()),
                size))
        {
            return false;
        }

        m_binaryFiles[objectname] = std::move(data);

        return true;
    }



    const TerrainConfig* getTerrainConfigByName(const std::string& terrainname) const {
        for (const auto& terrain : m_terrains)    {
            if (terrain.getName() == terrainname)
                return &terrain;
            }
        return nullptr;
    }

    const std::string* getModelFileName(const std::string& modelname) const {
        for (const auto& model : m_models)    {
            if (model.getName() == modelname)
                return &model.getModelPath();
            }
        return nullptr;
    }

    const BehaviourConfig& getBehaviourConfig() const
    {
        std::cout << "getBehaviourConfig this: " << this << std::endl;
        return behaviour_config;
    }


    const std::vector<unsigned char>& getBinaryFile(const std::string& filename) const {
        return m_binaryFiles.at(filename);
    }

    size_t getBinaryFileSize(const std::string& filename) const{
        return m_binaryFiles.at(filename).size();
    }

};
