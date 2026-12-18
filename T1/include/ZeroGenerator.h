#pragma once
#include "Generator.h"

namespace miit::algebra
{
    /** @brief Генератор, возвращающий ноль при каждом вызове. */
    class ZeroGenerator : public Generator
    {
    public:
        /** @brief Получить ноль. @return Всегда 0. */
        int generate() const override;
    };
}
