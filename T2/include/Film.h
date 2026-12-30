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
    /** @brief Создаёт фильм.
     * @param title Название.
     * @param plot Краткое содержание.
     * @param actors Актёры.
     * @param directors Режиссёры.
     * @param ageLimit Минимальный возраст. */
    Film(const std::string& title, const std::string& plot,
         const std::vector<std::string>& actors, const std::vector<std::string>& directors, const int ageLimit);
    /** @brief Уничтожает фильм через виртуальный деструктор. */
    virtual ~Film();

    /** @brief Получить название фильма. @return Название фильма. */
    const std::string& getTitle() const;
    /** @brief Возвращает возрастное ограничение. @return Возрастное ограничение в годах. */
    int getAgeLimit() const;
    /** @brief Формирует общую часть описания фильма. @return Общая часть описания. */
    std::string commonDescription() const;
    /** @brief Получить описание через виртуальный метод. @return Описание фильма. */
    std::string polymorphicDescription() const;
    /** @brief Возвращает описание фильма с учётом его вида. @return Текст описания. */
    virtual std::string description() const = 0;
};
