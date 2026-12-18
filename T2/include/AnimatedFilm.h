#pragma once
#include "Film.h"

namespace miit::cinema
{
    /** @brief Анимационный фильм. */
    class AnimatedFilm : public Film
    {
    public:
        /** @brief Использовать конструкторы базового класса Film. */
        using Film::Film;
        /** @brief Получить вид фильма. @return Строка «Анимационный фильм». */
        std::string getType() const override;
    };
}
