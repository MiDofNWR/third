#pragma once
#include <string>
#include <vector>

namespace miit::cinema
{
    /** @brief Фильм с описанием, создателями и возрастным ограничением. */
    class Film
    {
    private:
        int id;
        std::string title;
        std::string description;
        std::vector<std::string> actors;
        std::vector<std::string> directors;
        int ageLimit;
    public:
        Film(int id, std::string title, std::string description,
             std::vector<std::string> actors, std::vector<std::string> directors, int ageLimit);
        virtual ~Film() = default;
        int getId() const;
        const std::string& getTitle() const;
        const std::string& getDescription() const;
        const std::vector<std::string>& getActors() const;
        const std::vector<std::string>& getDirectors() const;
        int getAgeLimit() const;
        virtual std::string getType() const = 0;
    };
}
