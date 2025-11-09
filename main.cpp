#include <iostream>
#include <filesystem>
#include <vector>
#include <iomanip>
#include <ctime>

namespace fs = std::filesystem;

// Function to display the menu options
void displayMenu() {
    std::cout << "\n=== Simple File Explorer ===\n";
    std::cout << "Current directory: " << fs::current_path().string() << "\n\n";
    std::cout << "1. List files in current directory\n";
    std::cout << "2. Create a new directory\n";
    std::cout << "3. Delete a file\n";
    std::cout << "4. Move file\n";
    std::cout << "5. Open folder\n";
    std::cout << "6. Copy folder\n";
    std::cout << "7. Go back to parent directory\n";
    std::cout << "8. Exit\n";
    std::cout << "Enter your choice (1-8): ";
}

// Function to list all files in the current directory
void listFiles() {
    std::cout << "\nFiles in current directory:\n";
    std::cout << std::setw(30) << std::left << "Name" 
              << std::setw(10) << "Type" 
              << std::setw(10) << "Size(B)" << "\n";
    std::cout << std::string(50, '-') << "\n";

    for (const auto& entry : fs::directory_iterator(".")) {
        std::string type = fs::is_directory(entry) ? "Dir" : "File";
        uintmax_t size = type == "Dir" ? 0 : fs::file_size(entry);
        std::cout << std::setw(30) << std::left << entry.path().filename().string()
                  << std::setw(10) << type
                  << std::setw(10) << size << "\n";
    }
}

// Function to create a new directory
void createDirectory() {
    std::string dirName;
    std::cout << "Enter directory name: ";
    std::cin >> dirName;

    try {
        if (fs::create_directory(dirName)) {
            std::cout << "Directory created successfully!\n";
        } else {
            std::cout << "Failed to create directory.\n";
        }
    } catch (const fs::filesystem_error& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

// Function to delete a file
void deleteFile() {
    std::string fileName;
    std::cout << "Enter file name to delete: ";
    std::cin >> fileName;

    try {
        if (fs::remove(fileName)) {
            std::cout << "File deleted successfully!\n";
        } else {
            std::cout << "Failed to delete file.\n";
        }
    } catch (const fs::filesystem_error& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

// Function to display file information
void displayFileInfo() {
    std::string fileName;
    std::cout << "Enter file name: ";
    std::cin >> fileName;

    try {
        if (fs::exists(fileName)) {
            auto time = fs::last_write_time(fileName);
            auto fileSize = fs::file_size(fileName);
            
            std::cout << "\nFile Information:\n";
            std::cout << "Name: " << fileName << "\n";
            std::cout << "Size: " << fileSize << " bytes\n";
            std::cout << "Type: " << (fs::is_directory(fileName) ? "Directory" : "File") << "\n";
        } else {
            std::cout << "File does not exist.\n";
        }
    } catch (const fs::filesystem_error& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

// Function to move a file
void moveFile() {
    std::string sourceFile, destPath;
    std::cout << "Enter source file name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, sourceFile);
    std::cout << "Enter destination path: ";
    std::getline(std::cin, destPath);

    try {
        fs::path sourcePath = fs::path(sourceFile);
        fs::path destDirectory = fs::path(destPath);

        // Check if source exists
        if (!fs::exists(sourcePath)) {
            std::cout << "Source file does not exist.\n";
            return;
        }

        // Create destination directory if it doesn't exist
        if (!fs::exists(destDirectory)) {
            if (!fs::create_directories(destDirectory)) {
                std::cout << "Failed to create destination directory.\n";
                return;
            }
        }

        // Construct destination path
        fs::path destFilePath = destDirectory / sourcePath.filename();

        // Check if destination file already exists
        if (fs::exists(destFilePath)) {
            std::cout << "A file with the same name already exists in the destination.\n";
            std::string response;
            std::cout << "Do you want to overwrite? (y/n): ";
            std::getline(std::cin, response);
            if (response != "y" && response != "Y") {
                std::cout << "Move operation cancelled.\n";
                return;
            }
            fs::remove(destFilePath);
        }

        fs::rename(sourcePath, destFilePath);
        std::cout << "File moved successfully!\n";
    } catch (const fs::filesystem_error& e) {
        std::cout << "Error moving file: " << e.what() << "\n";
    }
}

// Function to open (navigate to) a folder
void openFolder() {
    std::string folderName;
    std::cout << "Enter folder name to open: ";
    std::cin >> folderName;

    try {
        if (!fs::exists(folderName)) {
            std::cout << "Folder does not exist.\n";
            return;
        }

        if (!fs::is_directory(folderName)) {
            std::cout << "'" << folderName << "' is not a directory.\n";
            return;
        }

        fs::current_path(folderName);
        std::cout << "Navigated to: " << fs::current_path().string() << "\n";
    } catch (const fs::filesystem_error& e) {
        std::cout << "Error opening folder: " << e.what() << "\n";
    }
}

// Function to go back to parent directory
void goToParentDirectory() {
    try {
        fs::path currentPath = fs::current_path();
        if (currentPath.has_parent_path()) {
            fs::current_path(currentPath.parent_path());
            std::cout << "Navigated to: " << fs::current_path().string() << "\n";
        } else {
            std::cout << "Already at root directory.\n";
        }
    } catch (const fs::filesystem_error& e) {
        std::cout << "Error navigating to parent directory: " << e.what() << "\n";
    }
}

// Function to copy a folder
void copyFolder() {
    std::string sourceFolder, destPath;
    std::cout << "Enter source folder name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, sourceFolder);
    std::cout << "Enter destination path: ";
    std::getline(std::cin, destPath);

    try {
        fs::path sourcePath = fs::path(sourceFolder);
        fs::path destDirectory = fs::path(destPath);

        // Validate source folder
        if (!fs::exists(sourcePath)) {
            std::cout << "Source folder does not exist.\n";
            return;
        }

        if (!fs::is_directory(sourcePath)) {
            std::cout << "'" << sourceFolder << "' is not a directory.\n";
            return;
        }

        // Create destination directory if it doesn't exist
        if (!fs::exists(destDirectory)) {
            if (!fs::create_directories(destDirectory)) {
                std::cout << "Failed to create destination directory.\n";
                return;
            }
        }

        // Construct destination path
        fs::path destFolderPath = destDirectory / sourcePath.filename();

        // Check if destination folder already exists
        if (fs::exists(destFolderPath)) {
            std::cout << "A folder with the same name already exists in the destination.\n";
            std::string response;
            std::cout << "Do you want to overwrite? (y/n): ";
            std::getline(std::cin, response);
            if (response != "y" && response != "Y") {
                std::cout << "Copy operation cancelled.\n";
                return;
            }
            fs::remove_all(destFolderPath);
        }

        // Create the destination folder
        fs::create_directories(destFolderPath);

        // Copy all contents recursively
        std::cout << "Copying files...\n";
        for (const auto& entry : fs::recursive_directory_iterator(sourcePath)) {
            const auto& path = entry.path();
            auto relativePath = fs::relative(path, sourcePath);
            auto targetPath = destFolderPath / relativePath;

            try {
                if (fs::is_directory(path)) {
                    fs::create_directories(targetPath);
                } else {
                    fs::copy_file(path, targetPath, fs::copy_options::overwrite_existing);
                }
                std::cout << "Copied: " << relativePath.string() << "\n";
            } catch (const fs::filesystem_error& e) {
                std::cout << "Error copying " << relativePath.string() << ": " << e.what() << "\n";
            }
        }

        std::cout << "Folder copied successfully!\n";
    } catch (const fs::filesystem_error& e) {
        std::cout << "Error copying folder: " << e.what() << "\n";
    }
}

int main() {
    int choice;
    
    // Main program loop
    do {
        displayMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                listFiles();
                break;
            case 2:
                createDirectory();
                break;
            case 3:
                deleteFile();
                break;
            case 4:
                moveFile();
                break;
            case 5:
                openFolder();
                break;
            case 6:
                copyFolder();
                break;
            case 7:
                goToParentDirectory();
                break;
            case 8:
                std::cout << "Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 8);

    return 0;
}