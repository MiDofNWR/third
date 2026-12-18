#pragma once
#include "Film.h"
#include "Ticket.h"
#include <memory>
#include <string>
#include <vector>

namespace miit::cinema
{
    /** @brief Сеанс в конкретном зале с учётом проданных мест. */
    class Session
    {
    private:
        int id;
        std::shared_ptr<const Film> film;
        int hall;
        std::string date;
        std::string time;
        int priceKopecks;
        int capacity;
        std::vector<Ticket> sales;
    public:
        Session(int id, std::shared_ptr<const Film> film, int hall, std::string date,
                std::string time, int priceKopecks, int capacity);
        int getId() const;
        const Film& getFilm() const;
        int getHall() const;
        const std::string& getDate() const;
        const std::string& getTime() const;
        int getPriceKopecks() const;
        int getCapacity() const;
        int getAvailableSeats() const;
        const std::vector<Ticket>& getSales() const;
        /** @brief Продать свободное место зрителю подходящего возраста. */
        Ticket sellTicket(int seat, int customerAge);
    };
}
