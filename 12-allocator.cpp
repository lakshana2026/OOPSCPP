#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>
#include <string>

using namespace std;

// Custom Allocator
template <typename T>
class CustomAllocator {
public:
    using value_type = T;
    CustomAllocator() {}
    template <typename U>
    CustomAllocator(const CustomAllocator<U>&) {}

    T* allocate(size_t n) {
        cout << "[Allocator] Reserved " << (n * sizeof(T))
             << " bytes for " << n << " record(s)\n";
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    void deallocate(T* p, size_t n) {
        cout << "[Allocator] Released " << (n * sizeof(T))
             << " bytes\n";
        ::operator delete(p);
    }
};

// Modified File Record
struct FileRecord {
    char fileName[50];
    int fileSize;
    bool readOnly;
};

// Add file record with binary serialization
void addFile() {
    CustomAllocator<FileRecord> alloc;
    FileRecord* staged = alloc.allocate(1);
    memset(staged, 0, sizeof(FileRecord));

    string tempName;
    char roChoice;

    cout << "Enter File Name: ";
    cin >> tempName;
    strncpy(staged->fileName, tempName.c_str(), sizeof(staged->fileName) - 1);
    staged->fileName[sizeof(staged->fileName) - 1] = '\0';

    cout << "Enter File Size (KB): ";
    cin >> staged->fileSize;

    cout << "Read-Only? (y/n): ";
    cin >> roChoice;
    staged->readOnly = (roChoice == 'y' || roChoice == 'Y');

    ofstream outFile("filesystem_v2.dat", ios::binary | ios::app);
    if (outFile) {
        outFile.write(reinterpret_cast<const char*>(staged), sizeof(FileRecord));
        outFile.close();
        cout << "Serialized '" << staged->fileName << "' to filesystem_v2.dat.\n";
    } else {
        cout << "Error: Unable to open filesystem_v2.dat for writing.\n";
    }

    alloc.deallocate(staged, 1);
}

// Display all file records and total storage
void displayFiles() {
    ifstream inFile("filesystem_v2.dat", ios::binary);
    if (!inFile) {
        cout << "No file system image found.\n";
        return;
    }

    FileRecord file{};
    int count = 0;
    long totalSize = 0;

    cout << "\n--- File System Records (v2) ---\n";
    while (inFile.read(reinterpret_cast<char*>(&file), sizeof(FileRecord))) {
        count++;
        totalSize += file.fileSize;
        cout << "#" << count
             << " | Name: " << file.fileName
             << " | Size: " << file.fileSize << " KB"
             << " | Mode: " << (file.readOnly ? "Read-Only" : "Read/Write")
             << "\n";
    }

    if (count == 0) {
        cout << "(Empty file system)\n";
    } else {
        cout << "--------------------------------\n";
        cout << "Total Files: " << count << " | Total Size: " << totalSize << " KB\n";
    }

    inFile.close();
}

// Search for a record by file name
void findFileByName() {
    string target;
    cout << "Enter File Name to search: ";
    cin >> target;

    ifstream inFile("filesystem_v2.dat", ios::binary);
    if (!inFile) {
        cout << "No file system image found.\n";
        return;
    }

    FileRecord file{};
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&file), sizeof(FileRecord))) {
        if (target == file.fileName) {
            cout << "Found -> Name: " << file.fileName
                 << ", Size: " << file.fileSize << " KB"
                 << ", Mode: " << (file.readOnly ? "Read-Only" : "Read/Write") << "\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Record '" << target << "' not found.\n";
    }

    inFile.close();
}

int main() {
    int choice = 0;
    do {
        cout << "\nMINI FILE SYSTEM SIMULATOR v2\n";
        cout << "1. Add File\n";
        cout << "2. Display Files & Summary\n";
        cout << "3. Search File by Name\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addFile();
                break;
            case 2:
                displayFiles();
                break;
            case 3:
                findFileByName();
                break;
            case 4:
                cout << "Closing File System Simulator v2...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    } while (choice != 4);

    return 0;
}
