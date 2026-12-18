#include "Session.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace miit::cinema
{
    Session::Session(int id, std::shared_ptr<const Film> film, int hall, std::string date,
                     std::string time, int priceKopecks, int capacity)
        : id(id), film(std::move(film)), hall(hall), date(std::move(date)), time(std::move(time)),
          priceKopecks(priceKopecks), capacity(capacity)
    {
        if (id <= 0 || !this->film || hall <= 0 || this->date.empty() || this->time.empty() || priceKopecks < 0 || capacity <= 0)
            throw std::invalid_argument("Некорректные данные сеанса.");
    }
    int Session::getId() const { return id; }
    const Film& Session::getFilm() const { return *film; }
    int Session::getHall() const { return hall; }
    const std::string& Session::getDate() const { return date; }
    const std::string& Session::getTime() const { return time; }
    int Session::getPriceKopecks() const { return priceKopecks; }
    int Session::getCapacity() const { return capacity; }
    int Session::getAvailableSeats() const { return capacity - static_cast<int>(sales.size()); }
    const std::vector<Ticket>& Session::getSales() const { return sales; }
    Ticket Session::sellTicket(int seat, int customerAge)
    {
        if (customerAge < 0 || customerAge > 150)
            throw std::invalid_argument("Некорректный возраст зрителя.");
        if (customerAge < film->getAgeLimit())
            throw std::invalid_argument("Возраст зрителя меньше ограничения фильма.");
        if (seat < 1 || seat > capacity)
            throw std::out_of_range("Места с таким номером нет в зале.");
        if (std::any_of(sales.begin(), sales.end(), [seat](const Ticket& ticket) { return ticket.getSeat() == seat; }))
            throw std::invalid_argument("Это место уже продано.");
        Ticket ticket(id, seat, priceKopecks);
        sales.push_back(ticket);
        return ticket;
    }
}
