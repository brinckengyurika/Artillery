#pragma once

#include <string>
#include <utility>
#include <vector>

class NodeIdentifier
{
private:
    std::string m_type;
    std::string m_name;

public:
    NodeIdentifier(
        std::string type,
        std::string name)
        : m_type(std::move(type)),
          m_name(std::move(name))
    {
    }

    const std::string& getType() const
    {
        return m_type;
    }

    const std::string& getName() const
    {
        return m_name;
    }

    bool operator==(const NodeIdentifier& other) const
    {
        return m_type == other.m_type &&
               m_name == other.m_name;
    }
};

using NodeIdentifierList = std::vector<NodeIdentifier>;
