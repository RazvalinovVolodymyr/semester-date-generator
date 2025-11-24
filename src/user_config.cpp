#include "user_config.hpp"
#include <iostream>

namespace a1 {

    void UserConfig::show()
    {
    }

    void UserConfig::add_user(std::string user, std::string group)
    {
        m_users_groups.push_back({ user, group });
    }

    void UserConfig::add_generated_date(const std::string& date)
    {
        m_schedule.push_back(date);
    }

} 