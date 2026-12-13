# CS300-Data-Structures-and-Algorithms-
Computer Science portfolio showcasing data structures, algorithm design, runtime analysis, and C++ implementations developed during CS-300 at Southern New Hampshire University.
# CS-300: Data Structures and Algorithms

## Overview

This repository showcases the knowledge and practical skills I developed throughout CS-300: Data Structures and Algorithms at Southern New Hampshire University (SNHU). The course emphasized algorithm design, computational efficiency, data structure selection, and the development of maintainable software applications using C++.

## Portfolio Artifacts

### Project One: Runtime and Memory Analysis

This project evaluates three fundamental data structures: vectors, hash tables, and binary search trees. The analysis examines their runtime complexity, memory requirements, advantages, and disadvantages to determine the most appropriate structure for the ABCU academic advising application.

### Project Two: ABCU Advising Assistance Program

This project implements a C++ command-line application using a binary search tree to manage academic course information. The application loads and validates course data from a CSV file, displays courses in alphanumeric order, and retrieves individual course information, including prerequisite course numbers and titles.

## Project Reflection

The primary problem addressed throughout these projects was designing and implementing an academic advising application that would allow advisors at ABCU to efficiently access computer science course information. The application needed to organize courses in alphanumeric order while supporting the retrieval of individual course titles and prerequisites. I approached this problem by developing pseudocode for vectors, hash tables, and binary search trees before evaluating their computational efficiency and memory requirements. This process reinforced the importance of selecting data structures based on application requirements rather than familiarity or convenience. Ultimately, I selected a binary search tree because its in-order traversal supports efficient, naturally ordered course listings while providing effective course retrieval when the tree is balanced.

Several challenges arose during development, particularly in file validation, duplicate course detection, prerequisite verification, and maintaining the efficiency of the binary search tree. I addressed these challenges through incremental development, instructor feedback, debugging, and testing. Implementing a two-pass validation process allowed prerequisite references to be verified after all courses had been loaded. I also incorporated temporary data storage to prevent invalid files from replacing previously validated course information. These improvements strengthened my understanding of defensive programming and the importance of anticipating unexpected input.

My work throughout this course has expanded my approach to software development by emphasizing algorithmic efficiency, structured planning, and informed design decisions before implementation. I now place greater importance on evaluating runtime complexity and memory consumption alongside functional requirements. Additionally, these projects strengthened my ability to develop maintainable, readable, and adaptable programs through modular functions, meaningful naming conventions, appropriate documentation, input validation, and responsible memory management. These practices will continue to influence my development as a software engineer and my approach to building reliable and scalable software solutions.

## Technical Skills Demonstrated

- Algorithm design and pseudocode development
- Big O notation and computational complexity
- Vectors, linked lists, hash tables, and binary search trees
- Sorting and searching algorithms
- Recursive tree traversal
- CSV file processing
- Input validation and error handling
- Dynamic memory management
- Modular and maintainable C++ development

## Development Tools

- C++
- Microsoft Visual Studio 2022
- Git and GitHub

## AI Usage Acknowledgment

Generative AI was used to support pseudocode review, algorithm analysis, code refinement, debugging assistance, and the organization of this portfolio reflection. I am responsible for reviewing, understanding, and verifying the final submitted work.

## Author

**Uchenna Nwaogbe**

Southern New Hampshire University

Bachelor of Science in Computer Science

Concentration in Software Engineering
