#include "BehaviourConfig.h"

#include <nlohmann/json.hpp>

#include <fstream>
#include <iostream>
#include <stdexcept>

using json = nlohmann::json;

bool BehaviourConfig::loadFromFile(const std::string& filename)
{
    std::cout << "loadFromFile this: " << this << std::endl;
    try
    {
        std::ifstream file(filename);

        if (!file.is_open())
        {
            std::cerr << "Cannot open state config: "
                      << filename << '\n';
            return false;
        }

        json root = json::parse(file);

        std::vector<StatusDefinition> statuses;
        std::vector<InitialStatus> initialStatuses;
        std::vector<StateTransition> transitions;

        // Status definitions
        for (const auto& entry : root.at("statuslist"))
        {
            StatusDefinition status;

            status.id = entry.at("id").get<unsigned int>();
            status.name = entry.at("name").get<std::string>();

            if (entry.contains("variables"))
            {
                const auto& variables = entry.at("variables");
                if (!variables.is_array())
                    throw std::runtime_error("Status variables must be an array: " + status.name);

                for (const auto& item : variables)
                {
                    StatusVariable variable;
                    variable.name = item.at("name").get<std::string>();
                    variable.type = item.at("type").get<std::string>();

                    for (const auto& existing : status.variables)
                    {
                        if (existing.name == variable.name)
                            throw std::runtime_error("Duplicate variable '" + variable.name +
                                                     "' in status " + status.name);
                    }

                    const bool hasValue = item.contains("value");
                    if (variable.type == "float")
                    {
                        variable.value = hasValue ? item.at("value").get<float>() : 0.0f;
                    }
                    else if (variable.type == "integer")
                    {
                        variable.value = hasValue ? item.at("value").get<int>() : 0;
                    }
                    else if (variable.type == "string")
                    {
                        variable.value = hasValue ? item.at("value").get<std::string>() : std::string{};
                    }
                    else if (variable.type == "3dvect")
                    {
                        Ogre::Vector3 vector = Ogre::Vector3::ZERO;
                        if (hasValue)
                        {
                            const auto& v = item.at("value");
                            vector = Ogre::Vector3(
                                v.at("x").get<float>(),
                                v.at("y").get<float>(),
                                v.at("z").get<float>());
                        }
                        variable.value = vector;
                    }
                    else
                    {
                        throw std::runtime_error("Unknown variable type '" + variable.type +
                                                 "' in status " + status.name);
                    }

                    status.variables.push_back(std::move(variable));
                }
            }

            statuses.push_back(std::move(status));
        }

        // Initial statuses
        std::cout << "read initial statuses ------------------------" << std::endl;
        for (const auto& entry : root.at("initialstatuses"))
        {
            InitialStatus initial;

            initial.type = entry.at("type").get<std::string>();
            initial.status = entry.at("status").get<unsigned int>();
            std::cout << initial.type << " : " << initial.status << std::endl;
            initialStatuses.push_back(std::move(initial));
        }
        std::cout << "read initial statuses ------------------------ end" << std::endl;
        // State transitions
        for (const auto& entry : root.at("transitions"))
        {
            StateTransition transition;

            transition.type = entry.at("type").get<std::string>();
            transition.from = entry.at("from").get<unsigned int>();
            transition.to = entry.at("to").get<unsigned int>();

            const auto& condition = entry.at("condition");

            // A JSON eredeti mezőneve: "comparision"
            transition.condition.comparison =
                condition.at("comparision").get<std::string>();

            transition.condition.variable =
                condition.at("variable").get<std::string>();

            transition.condition.op =
                condition.at("operator").get<std::string>();

            const auto& value = condition.at("value");

            if (value.is_boolean())
            {
                transition.condition.value = value.get<bool>();
            }
            else if (value.is_number())
            {
                transition.condition.value = value.get<double>();
            }
            else
            {
                throw std::runtime_error(
                    "Condition value must be boolean or numeric");
            }

            if (condition.contains("error_limit"))
            {
                transition.condition.errorLimit =
                    condition.at("error_limit").get<double>();
            }

            transitions.push_back(std::move(transition));
        }

        // Commit only after successful parsing
        m_statuses = std::move(statuses);
        m_initialStatuses = std::move(initialStatuses);
        m_transitions = std::move(transitions);
        for (const auto& initial : m_initialStatuses) {
            std::cout << "ALL initial.type: " << initial.type << " : " << initial.status << std::endl;
        }
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "StateConfig error: "
                  << e.what() << '\n';

        return false;
    }
}

unsigned int BehaviourConfig::getInitialStatus(
    const std::string& type) const {
    std::cout << "getInitialStatus this: " << this << std::endl;
    std::cout << "-----------------------------------------------------Initialstatus getInitialStatus start-------------------- " << type << " SIze: " << m_initialStatuses.size() << std::endl;
    for (auto& initial : m_initialStatuses) {
        std::cout << "ALL initial.type: " << initial.type << " : " << initial.status << std::endl;
    }


    for (auto& initial : m_initialStatuses) {
        std::cout << "initial.type: " << initial.type << " : " << initial.status << std::endl;
        if (initial.type == type) {
            return initial.status;
        }
    }
    std::cout << "-----------------------------------------------------Initialstatus getInitialStatus end-------------------- " << std::endl;
    return 0;
}

const StatusDefinition* BehaviourConfig::getStatusById(unsigned int id) const
{
    for (const auto& status : m_statuses)
    {
        if (status.id == id)
            return &status;
    }

    return nullptr;
}

std::vector<const StateTransition*> BehaviourConfig::getTransitionsFrom(
    const std::string& type,
    unsigned int status) const {
        std::vector<const StateTransition*> result;
        for (const auto& transition : m_transitions)
        {
            if (transition.type == type &&
                transition.from == status)
            {
                result.push_back(&transition);
            }
        }
        return result;
}

const StatusVariable* BehaviourConfig::getStatusVariable(
    unsigned int statusId, const std::string& variableName) const
{
    const StatusDefinition* status = getStatusById(statusId);
    if (!status)
        return nullptr;

    for (const auto& variable : status->variables)
    {
        if (variable.name == variableName)
            return &variable;
    }
    return nullptr;
}
