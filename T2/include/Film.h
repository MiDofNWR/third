#pragma once
#include <string>
#include <vector>

namespace miit::cinema
{
    /** @brief Фильм с описанием, создателями и возрастным ограничением. */
    class Film
    {
    private:
        int id; ///< Идентификатор фильма.
        std::string title; ///< Название фильма.
        std::string description; ///< Краткое содержание.
        std::vector<std::string> actors; ///< Актёры.
        std::vector<std::string> directors; ///< Режиссёры.
        int ageLimit; ///< Минимальный возраст зрителя.
    public:
        /** @brief Создать фильм.
         * @param id Положительный идентификатор.
         * @param title Непустое название.
         * @param description Краткое содержание.
         * @param actors Актёры.
         * @param directors Режиссёры.
         * @param ageLimit Минимальный возраст от 0 до 150 лет.
         * @throw std::invalid_argument При неверном идентификаторе, названии или возрасте. */
        Film(int id, std::string title, std::string description,
             std::vector<std::string> actors, std::vector<std::string> directors, int ageLimit);
        /** @brief Виртуальный деструктор базового класса. */
        virtual ~Film() = default;
        /** @brief Получить идентификатор. @return Номер фильма. */
        int getId() const;
        /** @brief Получить название. @return Ссылка на название. */
        const std::string& getTitle() const;
        /** @brief Получить содержание. @return Ссылка на описание. */
        const std::string& getDescription() const;
        /** @brief Получить актёров. @return Ссылка на список актёров. */
        const std::vector<std::string>& getActors() const;
        /** @brief Получить режиссёров. @return Ссылка на список режиссёров. */
        const std::vector<std::string>& getDirectors() const;
        /** @brief Получить ограничение. @return Минимальный возраст в годах. */
        int getAgeLimit() const;
        /** @brief Получить вид фильма. @return Название вида фильма. */
        virtual std::string getType() const = 0;
    };
}
