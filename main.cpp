#include <iostream>
#include "./src/app/processes/ProcessManagement.hpp"
#include "./src/app/processes/Task.hpp"
#include "./src/app/fileHandling/IO.hpp"

int main(int argc, char* argv[]) {
    std::string filePath;
    std::string action;

    // Allow CLI args: encrypt_decrypt.exe <filePath> <encrypt|decrypt>
    if (argc >= 3) {
        filePath = argv[1];
        action = argv[2];
    } else {
        std::cout << "Enter the file path: ";
        std::getline(std::cin, filePath);

        std::cout << "Enter the action (encrypt/decrypt): ";
        std::getline(std::cin, action);
    }

    try {
        IO io(filePath);
        std::fstream f_stream = std::move(io.getFileStream());

        if (f_stream.is_open()) {
            ProcessManagement processManagement;
            Action taskAction = (action == "encrypt") ? Action::ENCRYPT : Action::DECRYPT;
            auto task = std::make_unique<Task>(std::move(f_stream), taskAction, filePath);
            processManagement.submitToQueue(std::move(task));
            processManagement.executeTasks();
            std::cout << "Operation completed successfully!" << std::endl;
        } else {
            std::cout << "Unable to open file: " << filePath << std::endl;
        }
    } catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << std::endl;
    }

    return 0;
}