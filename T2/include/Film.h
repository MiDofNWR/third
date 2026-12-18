#pragma once

#include <string>
#include <vector>

/** @brief Базовый класс фильма. */
class Film {
private:
    std::string title; ///< Название фильма.
    std::string plot; ///< Краткое содержание.
    std::vector<std::string> actors; ///< Актёры.
    std::vector<std::string> directors; ///< Режиссёры.
    int ageLimit; ///< Минимальный возраст зрителя; 0 означает отсутствие ограничения.

public:
    /**
     * @brief Создаёт фильм.
     * @param title Название.
     * @param plot Краткое содержание.
     * @param actors Актёры.
     * @param directors Режиссёры.
     * @param ageLimit Минимальный возраст.
     */
    Film(const std::string& title, const std::string& plot,
         const std::vector<std::string>& actors, const std::vector<std::string>& directors, int ageLimit);
    virtual ~Film();

    /** @brief Возвращает название фильма. */
    const std::string& getTitle() const;
    /** @brief Возвращает возрастное ограничение. */
    int getAgeLimit() const;
    /** @brief Формирует общую часть описания фильма. */
    std::string commonDescription() const;
    /** @brief Возвращает описание фильма с учётом его вида. */
    virtual std::string description() const = 0;
};
