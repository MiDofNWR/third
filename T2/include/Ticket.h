#pragma once

namespace miit::cinema
{
    /** @brief Проданный билет. Цена хранится в копейках. */
    class Ticket
    {
    private:
        int sessionId; ///< Идентификатор сеанса.
        int seat; ///< Номер места.
        int priceKopecks; ///< Цена в копейках.
    public:
        /** @brief Создать билет.
         * @param sessionId Положительный номер сеанса.
         * @param seat Положительный номер места.
         * @param priceKopecks Неотрицательная цена в копейках.
         * @throw std::invalid_argument При неверных данных. */
        Ticket(int sessionId, int seat, int priceKopecks);
        /** @brief Получить номер сеанса. @return Идентификатор сеанса. */
        int getSessionId() const;
        /** @brief Получить номер места. @return Номер места. */
        int getSeat() const;
        /** @brief Получить цену. @return Цена в копейках. */
        int getPriceKopecks() const;
    };
}
