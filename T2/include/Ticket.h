#pragma once

namespace miit::cinema
{
    /** @brief Проданный билет. Цена хранится в копейках. */
    class Ticket
    {
    private:
        int sessionId;
        int seat;
        int priceKopecks;
    public:
        Ticket(int sessionId, int seat, int priceKopecks);
        int getSessionId() const;
        int getSeat() const;
        int getPriceKopecks() const;
    };
}
