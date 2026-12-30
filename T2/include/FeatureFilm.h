#pragma once
#include "Film.h"

/** @brief Игровой фильм. */
class FeatureFilm : public Film {
private:
    std::string genre; ///< Жанр фильма.
public:
    /** @brief Создаёт игровой фильм.
     * @param title Название.
     * @param plot Краткое содержание.
     * @param actors Актёры.
     * @param directors Режиссёры.
     * @param ageLimit Минимальный возраст.
     * @param genre Жанр. */
    FeatureFilm(const std::string& title, const std::string& plot,
                const std::vector<std::string>& actors, const std::vector<std::string>& directors,
                const int ageLimit, const std::string& genre);
    /** @brief Возвращает описание игрового фильма. @return Текст описания. */
    std::string description() const override;
};
