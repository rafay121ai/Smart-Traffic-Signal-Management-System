#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Strategy
{
public:
    virtual int getPriority(int cars, int wait) = 0;
    virtual ~Strategy() {}
};

class DensityStrategy : public Strategy
{
public:
    int getPriority(int cars, int wait)
    {
        if (wait >= 15)
        {
            return 1000 + wait * 50 + cars;
        }
        return cars * 10 + wait;
    }
};

class Signal
{
private:
    string direction;
    int cars;
    int waitTime;
    bool isGreen;

public:
    Signal(string dir)
    {
        direction = dir;
        cars = 0;
        waitTime = 0;
        isGreen = false;
    }

    string getDirection()
    {
        return direction;
    }

    int getCars()
    {
        return cars;
    }

    int getWaitTime()
    {
        return waitTime;
    }

    bool getIsGreen()
    {
        return isGreen;
    }

    void setCars(int c)
    {
        if (c < 0)
        {
            cars = 0;
        }
        else if (c > 60)
        {
            cars = 60;
        }
        else
        {
            cars = c;
        }
    }

    void removeCars(int c)
    {
        setCars(cars - c);
    }

    void incrementWait()
    {
        waitTime = waitTime + 1;
    }

    void resetWait()
    {
        waitTime = 0;
    }

    void turnGreen()
    {
        isGreen = true;
    }

    void turnRed()
    {
        isGreen = false;
    }

    void display()
    {
        cout << direction << " - Cars: " << cars << ", Wait: " << waitTime << "s, ";
        if (isGreen)
        {
            cout << "GREEN" << endl;
        }
        else
        {
            cout << "RED" << endl;
        }
    }
};

class Intersection
{
private:
    vector<Signal *> signals;
    Strategy *strategy;

public:
    Intersection(Strategy *strat)
    {
        strategy = strat;
        signals.push_back(new Signal("NORTH"));
        signals.push_back(new Signal("SOUTH"));
        signals.push_back(new Signal("EAST"));
        signals.push_back(new Signal("WEST"));
    }

    ~Intersection()
    {
        for (int i = 0; i < signals.size(); i++)
        {
            delete signals[i];
        }
        delete strategy;
    }

    Signal *getSignal(int i)
    {
        return signals[i];
    }

    vector<Signal *> getSignalsByPriority()
    {
        vector<Signal *> sorted;
        vector<bool> used;

        for (int i = 0; i < 4; i++)
        {
            used.push_back(false);
        }

        for (int i = 0; i < 4; i++)
        {
            int maxPriority = -1;
            int maxIndex = -1;

            for (int j = 0; j < 4; j++)
            {
                if (used[j] == false)
                {
                    int priority = strategy->getPriority(signals[j]->getCars(), signals[j]->getWaitTime());
                    if (priority > maxPriority)
                    {
                        maxPriority = priority;
                        maxIndex = j;
                    }
                }
            }

            if (maxIndex != -1)
            {
                sorted.push_back(signals[maxIndex]);
                used[maxIndex] = true;
            }
        }

        return sorted;
    }

    void display()
    {
        cout << "\n===== INTERSECTION STATUS =====" << endl;
        for (int i = 0; i < signals.size(); i++)
        {
            signals[i]->display();
        }
        cout << "===============================\n"
             << endl;
    }

    void updateWaitTimes(Signal *greenSignal)
    {
        for (int i = 0; i < signals.size(); i++)
        {
            if (signals[i] != greenSignal && signals[i]->getCars() > 0)
            {
                signals[i]->incrementWait();
            }
        }
    }

    void displayPriorities()
    {
        cout << "Priority Order: ";
        for (int i = 0; i < signals.size(); i++)
        {
            int p = strategy->getPriority(signals[i]->getCars(), signals[i]->getWaitTime());
            cout << signals[i]->getDirection() << "(" << p << ") ";
        }
        cout << endl;
    }
};

class Controller
{
private:
    Intersection *intersection;

    int carsToPass(int cars)
    {
        if (cars == 0)
        {
            return 0;
        }
        else if (cars < 10)
        {
            return cars;
        }
        else
        {
            return 10;
        }
    }

    void processSignal(Signal *s)
    {
        int toPass = carsToPass(s->getCars());
        cout << ">>> Processing " << s->getDirection() << ": " << toPass << " cars passing..." << endl;

        s->turnGreen();
        s->removeCars(toPass);

        for (int i = 0; i < 5; i++)
        {
            intersection->updateWaitTimes(s);
        }

        s->resetWait();
        s->turnRed();
        cout << "<<< " << s->getDirection() << " completed\n"
             << endl;
    }

public:
    Controller(Intersection *inter)
    {
        intersection = inter;
    }

    void runCycle()
    {
        intersection->display();
        intersection->displayPriorities();
        cout << endl;

        vector<Signal *> sortedSignals = intersection->getSignalsByPriority();

        vector<Signal *> urgentSignals;
        for (int i = 0; i < sortedSignals.size(); i++)
        {
            if (sortedSignals[i]->getWaitTime() >= 15 && sortedSignals[i]->getCars() > 0)
            {
                urgentSignals.push_back(sortedSignals[i]);
            }
        }

        if (urgentSignals.size() > 0)
        {
            cout << "URGENT SIGNALS DETECTED (" << urgentSignals.size() << "):\n";
            for (int i = 0; i < urgentSignals.size(); i++)
            {
                cout << "  - " << urgentSignals[i]->getDirection() << " waited "
                     << urgentSignals[i]->getWaitTime() << "s" << endl;
            }
            cout << endl;

            for (int i = 0; i < urgentSignals.size(); i++)
            {
                processSignal(urgentSignals[i]);
            }
            return;
        }

        if (sortedSignals[0]->getCars() > 0)
        {
            processSignal(sortedSignals[0]);
        }
        else
        {
            cout << "No cars waiting at any signal.\n"
                 << endl;
        }
    }
};

int main()
{
    cout << "====== SMART TRAFFIC SIGNAL SYSTEM ======" << endl;
    cout << "Rules:\n";
    cout << "- If wait time >= 15s: HIGH PRIORITY\n";
    cout << "- If cars < 10: Clear all\n";
    cout << "- If cars >= 10: Let 10 pass per cycle\n";
    cout << "- Max 60 cars per signal\n";
    cout << "=========================================\n"
         << endl;

    Intersection *intersection = new Intersection(new DensityStrategy());

    intersection->getSignal(0)->setCars(40);
    intersection->getSignal(1)->setCars(20);
    intersection->getSignal(2)->setCars(10);
    intersection->getSignal(3)->setCars(5);

    Controller *controller = new Controller(intersection);

    int cycle = 0;
    bool hasCars = true;

    while (hasCars)
    {
        cycle++;
        cout << "\n========== CYCLE " << cycle << " ==========";
        controller->runCycle();

        hasCars = false;
        for (int i = 0; i < 4; i++)
        {
            if (intersection->getSignal(i)->getCars() > 0)
            {
                hasCars = true;
                break;
            }
        }
    }

    cout << "\n\n*** ALL SIGNALS CLEARED! ***" << endl;
    cout << "Total cycles needed: " << cycle << endl;

    delete controller;
    delete intersection;

    return 0;
}