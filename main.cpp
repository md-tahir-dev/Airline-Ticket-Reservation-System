#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>
using namespace std;
class Flight
{
private:
    string flight_number;
    string origin;
    string destination;
    string departure_label;
    int seat_capacity;
    int booked_seat;
    double base_fare;

public:
    Flight(string fn, string o, string d,
           string dl, int sc, double f)
    {
        if (o.empty() || d.empty() || o == d)
        {
            cout << "Invalid origin/destination." << endl;
            exit(0);
        }
        if (sc <= 0 || f < 0)
        {
            cout << "Invalid seat capacity/base fare." << endl;
            exit(0);
        }
        this->flight_number = fn;
        this->origin = o;
        this->destination = d;
        this->departure_label = dl;
        this->seat_capacity = sc;
        this->base_fare = f;
        this->booked_seat = 0;
    }

    string getFlightNo() const
    {
        return flight_number;
    }
    double getFare() const
    {
        return base_fare;
    }
    int getBookedSeat() const
    {
        return booked_seat;
    }
    int getSeatCapacity() const
    {
        return seat_capacity;
    }
    bool checkSeats() const
    {
        return booked_seat < seat_capacity;
    }
    bool reserveSeat()
    {
        if (checkSeats())
        {
            booked_seat++;
            return true;
        }
        return false;
    }
    void releaseSeat()
    {
        if (booked_seat > 0)
        {
            booked_seat--;
        }
    }

    void displayFlight() const
    {
        cout << "\nFlight Number: " << flight_number
             << "\nOrigin: " << origin
             << "\nDestination: " << destination
             << "\nDeparture: " << departure_label
             << "\nCapacity: " << seat_capacity
             << "\nBooked Seats: " << booked_seat
             << "\nFare: " << base_fare
             << endl;
    }
};

class Passenger
{
private:
    string passenger_id;
    string passenger_name;
    string contact_information;

public:
    Passenger(string id, string name, string contact)
    {
        this->passenger_id = id;
        this->passenger_name = name;
        this->contact_information = contact;
    }
    string getPassengerID() const
    {
        return passenger_id;
    }
    void displayPassenger() const
    {
        cout << "\nPassenger ID: " << passenger_id
             << "\nPassenger Name: " << passenger_name
             << "\nPassenger Contact Information: " << contact_information
             << endl;
    }
};
class Ticket
{
private:
    string ticket_number;
    string passenger_id;
    string flight_number;
    int seat_number;
    double fare;
    string status;

public:
    Ticket(string tn, string pid, string fn, int sn, double f)
    {
        this->ticket_number = tn;
        this->passenger_id = pid;
        this->flight_number = fn;
        this->seat_number = sn;
        this->fare = f;
        this->status = "Active";
    }
    string getTicketNo() const
    {
        return ticket_number;
    }
    string getPassengerID() const
    {
        return passenger_id;
    }
    string getFlightNo() const
    {
        return flight_number;
    }
    string getStatus() const
    {
        return status;
    }
    void cancel()
    {
        this->status = "Cancelled";
    }
    void displayTicket() const
    {
        cout << "\nTicket Number: " << ticket_number
             << "\nPassenger ID: " << passenger_id
             << "\nFlight Number: " << flight_number
             << "\nSeat Number: " << seat_number
             << "\nFare: " << fare
             << "\nStatus: " << status
             << endl;
    }
};
class AirlineSystem
{
private:
    vector<Flight> flights;
    vector<Passenger> passengers;
    vector<Ticket> tickets;

public:
    void addFlight(Flight flight)
    {
        for (auto &f : flights)
        {
            if (f.getFlightNo() == flight.getFlightNo())
            {
                cout << "Duplicate flight number.\n";
                return;
            }
        }

        flights.push_back(flight);
        cout << "Flight added.\n";
    }

    void registerPassenger(Passenger p)
    {
        for (auto &pass : passengers)
        {
            if (pass.getPassengerID() == p.getPassengerID())
            {
                cout << "Duplicate passenger ID.\n";
                return;
            }
        }
        passengers.push_back(p);
        cout << "Passenger registered.\n";
    }

    Flight *findFlight(string flightNo)
    {
        for (auto &f : flights)
        {
            if (f.getFlightNo() == flightNo)
                return &f;
        }
        return nullptr;
    }

    Passenger *findPassenger(string pid)
    {
        for (auto &p : passengers)
        {
            if (p.getPassengerID() == pid)
                return &p;
        }
        return nullptr;
    }

    void bookTicket(string ticketNo,
                    string passengerID,
                    string flightNo)
    {
        for (auto &t : tickets)
        {
            if (t.getTicketNo() == ticketNo)
            {
                cout << "Duplicate ticket number.\n";
                return;
            }
        }

        Flight *flight = findFlight(flightNo);

        if (!flight)
        {
            cout << "Flight not found.\n";
            return;
        }

        if (!findPassenger(passengerID))
        {
            cout << "Passenger not found.\n";
            return;
        }

        for (auto &t : tickets)
        {
            if (t.getPassengerID() == passengerID &&
                t.getFlightNo() == flightNo &&
                t.getStatus() == "Active")
            {
                cout << "Duplicate active ticket not allowed.\n";
                return;
            }
        }

        if (!flight->reserveSeat())
        {
            cout << "Flight is full.\n";
            return;
        }

        int seatNo = flight->getBookedSeat();

        Ticket ticket(
            ticketNo,
            passengerID,
            flightNo,
            seatNo,
            flight->getFare());

        tickets.push_back(ticket);

        cout << "Ticket booked successfully.\n";
        cout << "Booked Seats: "
             << flight->getBookedSeat()
             << "/"
             << flight->getSeatCapacity()
             << "\n";
    }

    void cancelTicket(string ticketNo)
    {
        for (auto &t : tickets)
        {
            if (t.getTicketNo() == ticketNo)
            {
                if (t.getStatus() == "Cancelled")
                {
                    cout << "Ticket already cancelled.\n";
                    return;
                }

                Flight *flight =
                    findFlight(t.getFlightNo());

                if (flight)
                    flight->releaseSeat();

                t.cancel();

                cout << "Ticket cancelled.\n";

                if (flight)
                {
                    cout << "Booked Seats: "
                         << flight->getBookedSeat()
                         << "/"
                         << flight->getSeatCapacity()
                         << "\n";
                }

                return;
            }
        }

        cout << "Unknown ticket.\n";
    }

    void searchFlight(string flightNo)
    {
        Flight *f = findFlight(flightNo);

        if (f)
        {
            f->displayFlight();
        }
        else
        {
            cout << "Flight not found." << endl;
        }
    }

    void displayPassengerTickets(string passengerID)
    {
        bool found = false;
        for (auto &t : tickets)
        {
            if (t.getPassengerID() == passengerID)
            {
                t.displayTicket();
                found = true;
            }
        }
        if (!found)
        {
            cout << "No tickets founds." << endl;
        }
    }
};
int main()
{
    AirlineSystem airline;

    airline.addFlight(
        Flight("PK101",
               "Lahore",
               "Karachi",
               "10:00 AM",
               2,
               10000));

    airline.addFlight(
        Flight("PK102",
               "Islamabad",
               "Dubai",
               "7:00 PM",
               3,
               30000));

    airline.registerPassenger(
        Passenger("P001",
                  "Ali",
                  "03001234567"));

    airline.registerPassenger(
        Passenger("P002",
                  "Ahmed",
                  "03111234567"));

    airline.registerPassenger(
        Passenger("P001",
                  "Duplicate",
                  "99999"));

    airline.bookTicket(
        "T001",
        "P001",
        "PK101");

    airline.bookTicket(
        "T002",
        "P002",
        "PK101");

    airline.bookTicket(
        "T003",
        "P002",
        "PK101");

    airline.cancelTicket("T001");

    airline.bookTicket(
        "T004",
        "P002",
        "PK101");

    airline.cancelTicket("T001");

    airline.cancelTicket("XYZ");

    return 0;
}