#include<mutex>
#include<iostream>
#include<vector>
#include<time.h>
#include<thread>
#include<chrono>
// #include<gtest/gtest.h>

class Elevator {
private:
    int current_floor;
    mutable std::recursive_mutex mtx;

public:
    Elevator(int floor) {
        current_floor = floor;
    }

    ~Elevator() noexcept = default;

    int display_floor() const {
        std::lock_guard<std::recursive_mutex> lock(mtx);
        return current_floor;
    }

    int move(int current, int floor) {
        std::lock_guard<std::recursive_mutex> lock(mtx);
        std::cout << "Current floor: " << display_floor() << "." << std::endl;
        if (current_floor != current) {
            int time_to_move = abs(current_floor - current);
            while (time_to_move--) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
                current_floor += current_floor > current ? -1 : 1;
                std::cout << "Current floor: " << display_floor() << "." << std::endl;
            }
        }
        int time_to_move = abs(current_floor - floor);
        while (time_to_move--) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            current_floor += current > floor ? -1 : 1;
            std::cout << "Current floor: " << display_floor() << "." << std::endl;
        }
        return current_floor;
    }
};

class ElevatorController {
private:
    std::vector<Elevator*> elevators;
    
    Elevator* indicate_elevator(int current_floor) {
        if (elevators.empty()) {
            throw std::runtime_error("No elevator available!!");
        }
    
        int min_gap = INT32_MAX, min_index = -1;
    
        for (int i = 0; i < elevators.size(); ++i) {
            if (min_gap > abs(current_floor - elevators[i]->display_floor())) {
                min_gap = abs(current_floor - elevators[i]->display_floor());
                min_index = i;
            }
        }
        // std::cout << "Select elevator " << min_index << "." << std::endl;
        return elevators[min_index];
    }

public:
    ElevatorController() = default;

    ~ElevatorController() noexcept = default;

    void add_elevator(Elevator& elevator) {
        elevators.push_back(&elevator);
    }


    bool move_elevator(int from, int to) {
        Elevator* elevator = indicate_elevator(from);
        return elevator->move(from, to) == to;
    }
};

class UserInterface {
public:
    void move(ElevatorController& elevator_controller) {
        int current, desired;
        std::cout << "=======================================================================" << std::endl;
        std::cout << "Please input your current floor and desired floor(separate with space)." << std::endl;
        std::cin >> current >> desired;
        if (current != desired) {
            if (elevator_controller.move_elevator(current, desired)) {
                std::cout<< "You now move to " << desired << " floor." << std::endl;
            }
            else {
                throw std::runtime_error("Move failed!!");
            }
        }
        std::cout << "=======================================================================" << std::endl;
    }
};

int main() {
    Elevator elevator1(1), elevator2(1);
    ElevatorController elevator_controller;
    elevator_controller.add_elevator(elevator1);
    elevator_controller.add_elevator(elevator2);
    UserInterface user_interface;
    while (true) {
        user_interface.move(elevator_controller);
    }
}