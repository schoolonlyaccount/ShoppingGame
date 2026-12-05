// GameManager.h
#pragma once

// C++ standard library imports
#include <iostream>
#include <functional>
#include <array>
#include <string>
#include <vector>
#include <map>
#include <random>
#include <algorithm>
#include <cstddef>
#include <chrono>

// My file imports
#include "./helpers.h"

// ...
class GameManager
{
private:
    // States
    enum class State : std::size_t
    {
        MainMenu,
        SelectDifficulty,
        ViewObjective,
        PlayHub,
        PlayAisle,
        PlayItem,
        PlayCart,
        PlayList,
        Ending,
        Exit // Terminal state; no handler required
    };

    // Current state to start in
    inline static State current_state = State::MainMenu;
    inline static State previous_state = current_state;

    // Helper methods
    // Updates the current state while preserving the previous state for navigation
    static void change_state(State new_state)
    {
        previous_state = current_state;
        current_state = new_state;
    }
    // Returns to the state that was active before the current one
    static void to_previous_state()
    {
        current_state = previous_state;
    }
    // Displays a header with the provided name
    static void display_state_header(const std::string &name)
    {
        clear_console();
        print("===============================>");
        print(name);
        print("===============================>");
    }
    // Handles invalid choices by displaying a message and awaiting input to proceed
    static void invalid_choice()
    {
        clear_console();
        get_input("Invalid choice. Try again.\nPress Enter to continue...");
    }
    // Initializes the countdown timer using a steady clock to ensure consistent timing
    static void start_timer(int seconds)
    {
        data->deadline = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
        data->timer_started = true;
    }
    // Calculates the remaining time in seconds, rounding up to avoid displaying zero while any time remains
    static int get_remaining_time()
    {
        if (!data->timer_started)
        {
            return 0;
        }

        const auto remaining = data->deadline - std::chrono::steady_clock::now();

        return static_cast<int>(std::max<int64_t>(0, (remaining.count() + 999999999) / 1000000000));
    }
    // Checks whether the countdown timer has reached its deadline
    static bool is_time_up()
    {
        return data->timer_started && std::chrono::steady_clock::now() >= data->deadline;
    }
    // Displays the remaining time in minutes and seconds
    static void display_timer()
    {
        const int remaining = get_remaining_time();

        const int minutes = remaining / 60;
        const int seconds = remaining % 60;

        print("Time remaining: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds));
        print("===============================>");
    }

    // Stores the game's data, including difficulty, supermarket information, shopping lists, shopping carts, and timer information
    struct Data
    {
        enum class Difficulty : std::size_t
        {
            Easy = 6,
            Normal = 12,
            Hard = 18
        };
        Difficulty difficulty;

        struct AisleData
        {
            std::string name;
            std::vector<std::string> items;
        };
        const std::vector<AisleData> aisles;
        std::size_t current_aisle;
        bool in_aisle;

        std::size_t current_item;

        std::map<std::string, int> shopping_list;
        std::map<std::string, int> shopping_cart;

        std::chrono::steady_clock::time_point deadline;
        bool timer_started;

        Data() : difficulty(Difficulty::Normal), aisles{{"Bakery",
                                                         {"Bread",
                                                          "Bagels",
                                                          "Croissants",
                                                          "Donuts",
                                                          "Muffins",
                                                          "Cookies",
                                                          "Cake",
                                                          "Pie",
                                                          "Tortillas",
                                                          "Dinner Rolls"}},
                                                        {"Produce",
                                                         {"Apples",
                                                          "Bananas",
                                                          "Oranges",
                                                          "Strawberries",
                                                          "Grapes",
                                                          "Watermelon",
                                                          "Lettuce",
                                                          "Tomatoes",
                                                          "Carrots",
                                                          "Potatoes",
                                                          "Onions",
                                                          "Broccoli"}},
                                                        {"Meat",
                                                         {"Beef",
                                                          "Chicken",
                                                          "Pork",
                                                          "Ground Beef",
                                                          "Bacon",
                                                          "Sausages",
                                                          "Turkey",
                                                          "Ham",
                                                          "Steak",
                                                          "Chicken Wings"}},
                                                        {"Dairy",
                                                         {"Milk",
                                                          "Eggs",
                                                          "Cheese",
                                                          "Butter",
                                                          "Yogurt",
                                                          "Cream",
                                                          "Sour Cream",
                                                          "Cottage Cheese",
                                                          "Whipped Cream",
                                                          "Cream Cheese"}},
                                                        {"Frozen Foods",
                                                         {"Ice Cream",
                                                          "Frozen Pizza",
                                                          "Frozen Fries",
                                                          "Frozen Vegetables",
                                                          "Frozen Berries",
                                                          "Chicken Nuggets",
                                                          "Fish Sticks",
                                                          "Frozen Waffles",
                                                          "Frozen Burritos",
                                                          "Frozen Meals"}},
                                                        {"Beverages",
                                                         {"Water",
                                                          "Orange Juice",
                                                          "Apple Juice",
                                                          "Soda",
                                                          "Lemonade",
                                                          "Coffee",
                                                          "Tea",
                                                          "Energy Drinks",
                                                          "Sports Drinks",
                                                          "Chocolate Milk"}},
                                                        {"Snacks",
                                                         {"Potato Chips",
                                                          "Pretzels",
                                                          "Popcorn",
                                                          "Crackers",
                                                          "Chocolate",
                                                          "Candy",
                                                          "Granola Bars",
                                                          "Peanuts",
                                                          "Trail Mix",
                                                          "Gum"}},
                                                        {"Canned and Dry Goods",
                                                         {"Rice",
                                                          "Pasta",
                                                          "Cereal",
                                                          "Oatmeal",
                                                          "Flour",
                                                          "Sugar",
                                                          "Canned Beans",
                                                          "Canned Corn",
                                                          "Canned Soup",
                                                          "Peanut Butter",
                                                          "Jelly",
                                                          "Cooking Oil"}}},
                 current_aisle(0), in_aisle(false), current_item(0), shopping_list{}, shopping_cart{}, deadline{}, timer_started(false) {}
    };
    // Dynamically allocates the game's data to demonstrate the use of new and delete
    inline static Data *data = new Data();

    // Code for each state
    inline static const std::array<void (*)(), 9> state_handlers =
        {
            // MainMenu
            []()
            {
                // Visuals
                display_state_header("MAIN MENU");
                print("\nChoices:");
                print("1. Play game");
                print("\n0. Exit game");

                // Get input
                std::string choice = get_input("\nYour choice: ");

                // Handle input
                if (choice == "1")
                {
                    change_state(State::SelectDifficulty);
                }
                else if (choice == "0")
                {
                    change_state(State::Exit);
                }
                else
                {
                    invalid_choice();
                }
            },

            // SelectDifficulty
            []()
            {
                // Visuals
                display_state_header("SELECT DIFFICULTY");
                print("\nChoices:");
                print("1. Easy      (" + std::to_string(static_cast<std::size_t>(Data::Difficulty::Easy)) + " unique items)");
                print("2. Normal    (" + std::to_string(static_cast<std::size_t>(Data::Difficulty::Normal)) + " unique items)");
                print("3. Hard      (" + std::to_string(static_cast<std::size_t>(Data::Difficulty::Hard)) + " unique items)");
                print("\n0. Go back");

                // Get input
                std::string choice = get_input("\nYour choice: ");

                // Handle input
                if (choice == "1")
                {
                    data->difficulty = Data::Difficulty::Easy;
                    change_state(State::ViewObjective);
                }
                else if (choice == "2")
                {
                    data->difficulty = Data::Difficulty::Normal;
                    change_state(State::ViewObjective);
                }
                else if (choice == "3")
                {
                    data->difficulty = Data::Difficulty::Hard;
                    change_state(State::ViewObjective);
                }
                else if (choice == "0")
                {
                    change_state(State::MainMenu);
                }
                else
                {
                    invalid_choice();
                }
            },

            // ViewObjective
            []()
            {
                // Visuals and await input to proceed
                display_state_header("OBJECTIVE");
                get_input("\nMatch your shopping cart exactly as your shopping list and checkout before time is up. You have 7 minutes.\n\nPress Enter to begin...");

                // Make shopping list and cart empty
                data->shopping_list.clear();
                data->shopping_cart.clear();

                // Collects all available supermarket items, shuffles them, and randomly selects items and quantities for the shopping list
                std::vector<std::string> items;
                for (const auto &aisle : data->aisles)
                {
                    for (const auto &item : aisle.items)
                    {
                        items.push_back(item);
                    }
                }
                std::random_device rd;
                std::mt19937 gen(rd());
                std::shuffle(items.begin(), items.end(), gen);
                std::uniform_int_distribution<> quantity(1, 5);
                const std::size_t count = std::min(static_cast<std::size_t>(data->difficulty), items.size());
                for (std::size_t i = 0; i < count; ++i)
                {
                    data->shopping_list[items[i]] = quantity(gen);
                }

                // Start timer (7 minutes)
                start_timer(420);

                change_state(State::PlayHub);
            },

            // PlayHub
            []()
            {
                // Visuals
                display_state_header("SUPERMARKET");
                display_timer();
                print("\nYou are in: Hub");
                print("\nChoices:");
                for (std::size_t i = 0; i < data->aisles.size(); i++)
                {
                    print(std::to_string(i + 1) + ". Enter: " + data->aisles[i].name);
                }
                print("\n0. Checkout");
                print("-1. View shopping cart");
                print("-2. View shopping list");

                // Get input
                std::string choice = get_input("\nYour choice: ");

                // Handle input
                if (choice == "0")
                {
                    change_state(State::Ending);
                }
                else if (choice == "-1")
                {
                    change_state(State::PlayCart);
                }
                else if (choice == "-2")
                {
                    change_state(State::PlayList);
                }
                else
                {
                    // Converts the user's input into an integer and verifies that the entire input is valid before proceeding
                    try
                    {
                        std::size_t pos = 0;
                        const int index = stoi(choice, &pos);
                        if (pos != choice.size())
                        {
                            invalid_choice();
                        }
                        else if (index >= 1 && static_cast<std::size_t>(index) <= data->aisles.size())
                        {
                            data->in_aisle = true;
                            data->current_aisle = static_cast<std::size_t>(index) - 1;
                            change_state(State::PlayAisle);
                        }
                        else
                        {
                            invalid_choice();
                        }
                    }
                    catch (...)
                    {
                        invalid_choice();
                    }
                }
            },

            // PlayAisle
            []()
            {
                // Visuals
                display_state_header("SUPERMARKET");
                display_timer();
                print("\nYou are in: " + data->aisles[data->current_aisle].name);
                print("\nChoices:");
                for (std::size_t i = 0; i < data->aisles[data->current_aisle].items.size(); i++)
                {
                    print(std::to_string(i + 1) + ". Choose: " + data->aisles[data->current_aisle].items[i]);
                }
                print("\n0. Go back");
                print("-1. View shopping cart");
                print("-2. View shopping list");

                // Get input
                std::string choice = get_input("\nYour choice: ");

                // Handle input
                if (choice == "0")
                {
                    change_state(State::PlayHub);
                }
                else if (choice == "-1")
                {
                    change_state(State::PlayCart);
                }
                else if (choice == "-2")
                {
                    change_state(State::PlayList);
                }
                else
                {
                    // Converts the user's input into an integer and verifies that the entire input is valid before proceeding
                    try
                    {
                        std::size_t pos = 0;
                        const int index = stoi(choice, &pos);
                        if (pos != choice.size())
                        {
                            invalid_choice();
                        }
                        else if (index >= 1 && static_cast<std::size_t>(index) <= data->aisles[data->current_aisle].items.size())
                        {
                            data->current_item = static_cast<std::size_t>(index) - 1;

                            change_state(State::PlayItem);
                        }
                        else
                        {
                            invalid_choice();
                        }
                    }
                    catch (...)
                    {
                        invalid_choice();
                    }
                }
            },

            // PlayItem
            []()
            {
                // Visuals
                display_state_header("SUPERMARKET");
                display_timer();
                const std::string item = data->aisles[data->current_aisle].items[data->current_item];
                print("\nCurrent item: " + item);

                // Get input
                std::string input = get_input("Enter quantity: ");

                // Handle input
                if (input.empty())
                {
                    invalid_choice();
                    return;
                }

                // Converts the entered quantity into an integer and ensures that no invalid characters or negative quantities are accepted
                try
                {
                    std::size_t pos = 0;
                    const int quantity = std::stoi(input, &pos);

                    if (pos != input.size() || quantity < 0)
                    {
                        invalid_choice();
                    }
                    else if (quantity == 0)
                    {
                        data->shopping_cart.erase(item);

                        to_previous_state();
                    }
                    else
                    {
                        data->shopping_cart[item] = quantity;

                        to_previous_state();
                    }
                }
                catch (...)
                {
                    invalid_choice();
                }
            },

            // PlayCart
            []()
            {
                // Visuals
                display_state_header("SHOPPING CART");
                display_timer();
                print("\nItems:");
                if (!data->shopping_cart.empty())
                {
                    for (const auto &item : data->shopping_cart)
                    {
                        print("- " + item.first + ": " + std::to_string(item.second) + "x");
                    }
                }
                else
                {
                    print("- Nothing");
                }

                // Await input to proceed
                get_input("\nPress Enter to go back...");

                to_previous_state();
            },

            // PlayList
            []()
            {
                // Visuals
                display_state_header("SHOPPING LIST");
                display_timer();
                print("\nItems:");
                for (const auto &item : data->shopping_list)
                {
                    print("- " + item.first + ": " + std::to_string(item.second) + "x");
                }

                // Await input to proceed
                get_input("\nPress Enter to go back...");

                to_previous_state();
            },

            // Ending
            []()
            {
                // Determine type of ending
                std::string end_message;
                bool did_win;
                if (!is_time_up())
                {
                    // Determine whether the player successfully matched the shopping cart to the shopping list before the timer expired
                    const bool cart_matches = (data->shopping_cart == data->shopping_list);
                    if (cart_matches)
                    {
                        end_message = "\nCongratulations! You checked out with the correct shopping cart in time.";
                        did_win = true;
                    }
                    else
                    {
                        end_message = "\nUnfortunate! You checked out with the incorrect shopping cart.";
                        did_win = false;
                    }
                }
                else
                {
                    end_message = "\nUnfortunate! You ran out of time.";
                    did_win = false;
                }

                // Visuals
                display_state_header(did_win ? "SUCCESS" : "FAILURE");
                print(end_message);

                // Await input to proceed
                get_input("\nPress Enter to go back to main menu...");

                // Stop timer
                data->timer_started = false;

                change_state(State::MainMenu);
            }};

    // ...
    static_assert(
        static_cast<std::size_t>(State::Exit) == state_handlers.size());

public:
    // Delete constructor since it won't be used
    GameManager() = delete;

    // Run the system
    static void run()
    {
        // Reallocate if pointer null
        if (data == nullptr)
        {
            data = new Data();
        }

        // Loop until State is to Exit
        while (current_state != State::Exit)
        {
            // Check if timer is up and handle accordingly
            if (data->timer_started && is_time_up() && current_state != State::Ending && current_state != State::MainMenu)
            {
                change_state(State::Ending);
            }

            // Execute the code of the current state
            state_handlers[static_cast<std::size_t>(current_state)]();
        }

        // Releases dynamically allocated memory to prevent memory leaks
        delete data;
        data = nullptr;

        // Resets the game states so the game can be run again
        current_state = State::MainMenu;
        previous_state = current_state;
    }
};