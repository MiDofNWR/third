#include "Ticket.h"
#include <stdexcept>
namespace miit::cinema
{
    Ticket::Ticket(int sessionId, int seat, int priceKopecks)
        : sessionId(sessionId), seat(seat), priceKopecks(priceKopecks)
    {
        if (sessionId <= 0 || seat <= 0 || priceKopecks < 0)
            throw std::invalid_argument("Некорректные данные билета.");
    }
    int Ticket::getSessionId() const { return sessionId; }
    int Ticket::getSeat() const { return seat; }
    int Ticket::getPriceKopecks() const { return priceKopecks; }
}
