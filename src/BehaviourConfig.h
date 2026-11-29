
#pragma once

#include <string>
#include <vector>
#include <variant>
#include <optional>
#include <unordered_map>
#include <cstdint>
#include <OgreVector3.h>

using StatusVariableValue = std::variant<float, Ogre::Vector3, int, std::string>;

struct StatusVariable
{
    std::string name;
    std::string type;
    StatusVariableValue value = 0.0f;
};

struct StatusDefinition
{
    int id = 0;
    std::string name;
    std::vector<StatusVariable> variables;
};

struct InitialStatus
{
    std::string type;
    int status = 0;
};

struct TransitionCondition
{
    std::string comparison;
    std::string variable;
    std::string op;

    std::variant<bool, double> value = false;

    std::optional<double> errorLimit;
};

struct StateTransition
{
    std::string type;

    unsigned int from = 0;
    unsigned int to = 0;

    TransitionCondition condition;
};

class BehaviourConfig {
    public:
        bool loadFromFile(const std::string& filename);

        const std::vector<StatusDefinition>& getStatuses() const
        {
            return m_statuses;
        }

        const std::vector<InitialStatus>& getInitialStatuses() const
        {
            return m_initialStatuses;
        }

        const std::vector<StateTransition>& getTransitions() const
        {
            return m_transitions;
        }

        unsigned int getInitialStatus(const std::string& type) const;

        const StatusDefinition* getStatusById(unsigned int id) const;

        const StatusVariable* getStatusVariable(
            unsigned int statusId, const std::string& variableName) const;

        std::vector<const StateTransition*> getTransitionsFrom(
            const std::string& type,
            unsigned int status) const;

    private:
        std::vector<StatusDefinition> m_statuses;
        std::vector<InitialStatus> m_initialStatuses;
        std::vector<StateTransition> m_transitions;
};
