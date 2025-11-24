#pragma once

#include <vector>
#include <string>

namespace a1 {

    class UserConfig
    {
    public:
        UserConfig() = default;
        ~UserConfig() = default;

        void show();

        void add_user(std::string user, std::string group);

        void add_generated_date(const std::string& date);

    private:
        struct GroupEntity
        {
            std::string user;
            std::string group;
        };

        std::vector<GroupEntity> m_users_groups;
        
        std::vector<std::string> m_schedule;
    };

}