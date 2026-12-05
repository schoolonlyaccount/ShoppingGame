# Overview

As a software engineer, I am working to expand my understanding of how computers operate at a low level while exploring different languages, concepts, and coding features. My goal is to strengthen my programming skills and gain hands-on experience through developing simple software applications.

I developed a console-based C++ shopping game in which players navigate a virtual supermarket, select items from different aisles, and fill their shopping cart to match a randomly generated shopping list. Players can choose between three difficulty levels: Easy, Normal, and Hard, which determine the number of unique items on their shopping list. Each game has a seven-minute countdown, and players must ensure that their cart contains the exact items and quantities listed before checking out. The game includes interactive menus for navigating supermarket aisles, viewing the shopping cart, and reviewing the shopping list. This software demonstrates several fundamental and intermediate C++ programming concepts, including object-oriented programming, classes, structs, enums, pointers, dynamic memory allocation, arrays, vectors, maps, loops, conditional statements, functions, lambda expressions, exception handling, random number generation, and time management using the Chrono library. It also implements a state-based system to manage the different screens and stages of the game.

I created this software as a hands-on learning project to strengthen my understanding of C++ syntax and programming concepts. My goal was to apply what I learned by developing a functional, interactive application rather than simply writing isolated code examples. Through this project, I gained practical experience working with data structures, managing dynamically allocated memory, organizing code using classes and structs, implementing state-based logic, and handling user input. I also wanted to challenge myself to combine multiple programming concepts into a complete application while improving my problem-solving skills and understanding of software development.

# Development Environment

## The tools I used to develop this software were:
- **Visual Studio Code (VSCode):** Used as my primary code editor to write, edit, organize, and manage the C++ source and header files.
- **Visual Studio Code C/C++ Extension Pack:** Used to enhance the C++ development environment by providing features such as IntelliSense, code completion, syntax highlighting, code navigation, and debugging support.
- **G++ (GNU C++ Compiler):** Used to compile my C++ source code into an executable program. It also helped identify compilation errors during development.
- **C++ Standard Library:** Used to access built-in functionality for handling input and output, managing data structures, generating random values, and tracking time.

The programming language I used to develop this software was C++. C++ is a general-purpose programming language that supports procedural, object-oriented, and generic programming. It provides features such as classes, structs, functions, pointers, dynamic memory allocation, and various data structures, making it suitable for developing efficient and interactive applications.

## C++ Standard Library Headers used:
- ```<iostream>``` – Handles console input and output.
- ```<string>``` – Provides functionality for storing and manipulating text.
- ```<vector>``` – Stores collections of supermarket aisles and items.
- ```<map>``` – Stores shopping list and shopping cart items along with their quantities.
- ```<array>``` – Stores the game's state handler functions.
- ```<random>``` – Generates random shopping lists and item quantities.
- ```<algorithm>``` – Provides algorithms such as shuffling collections and finding minimum and maximum values.
- ```<chrono>``` – Provides time-related functionality for implementing the countdown timer.
- ```<functional>``` – Provides function-related utilities.
- ```<cstddef>``` – Defines standard types such as std::size_t.
- ```<cstdlib>``` – Provides general-purpose utility functions.

I also created a custom header file (helpers.h) to organize reusable helper functions, such as displaying text, clearing the console, and receiving user input.

# Useful Websites

- [ChatGPT](https://chatgpt.com/)
- [CPP Reference](https://cppreference.com/)

# Future Work

- **Improve:** Give each difficulty level its own time limit to provide a more balanced challenge. For example, Easy could have a longer time limit, while Hard could have a shorter one.
- **Add:** Implement a save file to store the fastest completion times for each difficulty level. This would allow players to track their performance across multiple game sessions.
- **Add:** Add more aisles and items to increase variety and make each shopping experience more interesting.