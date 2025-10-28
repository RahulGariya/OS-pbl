#include <iostream>
#include "ProcessManagement.hpp"
#include "../encryptDecrypt/Cryption.hpp"

#ifdef _WIN32
#include <windows.h>
#include <process.h>
#else
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>
#endif

ProcessManagement::ProcessManagement() {}

bool ProcessManagement::submitToQueue(std::unique_ptr<Task> task) {
    taskQueue.push(std::move(task));
    return true;
}

void ProcessManagement::executeTasks() {
    while (!taskQueue.empty()) {
        std::unique_ptr<Task> taskToExecute = std::move(taskQueue.front());
        taskQueue.pop();
        std::cout << "Executing task: " << taskToExecute->toString() << std::endl;
        
#ifdef _WIN32
        // Windows implementation using CreateProcess
        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));
        
        // Prepare command line for Windows
        std::string cmdLine = "cryption.exe \"" + taskToExecute->toString() + "\"";
        
        // Create the process
        if (CreateProcessA(
            "cryption.exe",           // Application name
            const_cast<char*>(cmdLine.c_str()), // Command line
            NULL,                     // Process security attributes
            NULL,                     // Thread security attributes
            FALSE,                    // Inherit handles
            0,                        // Creation flags
            NULL,                     // Environment
            NULL,                     // Current directory
            &si,                      // Startup info
            &pi                       // Process information
        )) {
            // Wait for the process to complete
            WaitForSingleObject(pi.hProcess, INFINITE);
            
            // Close handles
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        } else {
            std::cerr << "Error creating process: " << GetLastError() << std::endl;
        }
#else
        // Unix implementation using fork/exec
        int childProcessToRun = fork();
        if (childProcessToRun == 0) {
            // Child process
            std::string taskStr = taskToExecute->toString();
            char* args[3];
            args[0] = strdup("./cryption");  // Use the correct path to your cryption executable
            args[1] = strdup(taskStr.c_str());
            args[2] = nullptr;
            execv("./cryption", args);  // Use the correct path to your cryption executable
            // If execv returns, there was an error
            std::cerr << "Error executing cryption" << std::endl;
            exit(1);
        } else if (childProcessToRun > 0) {
            // Parent process
            // Wait for the child process to complete
            int status;
            waitpid(childProcessToRun, &status, 0);
        } else {
            // Fork failed
            std::cerr << "Fork failed" << std::endl;
            exit(1);
        }
#endif
    }
}