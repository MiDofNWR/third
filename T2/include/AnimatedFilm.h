#pragma once
#include "Film.h"

/** @brief Анимационный фильм. */
class AnimatedFilm : public Film {
private:
    std::string animationType; ///< Вид анимации.
public:
    /** @brief Создаёт анимационный фильм.
     * @param title Название.
     * @param plot Краткое содержание.
     * @param actors Актёры озвучивания.
     * @param directors Режиссёры.
     * @param ageLimit Минимальный возраст.
     * @param animationType Вид анимации. */
     AnimatedFilm(const std::string& title, const std::string& plot,
                 const std::vector<std::string>& actors, const std::vector<std::string>& directors,
                 const int ageLimit, const std::string& animationType);
    /** @brief Возвращает описание анимационного фильма. @return Текст описания. */
    std::string description() const override;
};
