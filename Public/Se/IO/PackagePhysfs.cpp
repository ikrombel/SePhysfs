#include "PackagePhysfs.h"

#include <Se/Console.hpp>

#include <physfs.h>
#include <algorithm>


namespace Se
{

class PhysfsGuard
{
public:
    PhysfsGuard(const char* mountDir)
    {
        mountDir_ = mountDir;
        PHYSFS_init(nullptr);
        PHYSFS_mount(mountDir_, mountDir_, 0);
    }

    ~PhysfsGuard()
    {
        PHYSFS_unmount(mountDir_);
        PHYSFS_deinit();
    }
private:
    const char* mountDir_;
};


PackagePhysfs::PackagePhysfs()
{
    
}

PackagePhysfs::PackagePhysfs(const String& zipName, unsigned startOffset)
{
    Open(zipName);
}

PackagePhysfs::~PackagePhysfs()
{

}

bool PackagePhysfs::Open(const String& zipName, bool readMode)
{
    fileName_ = zipName;

    entries_.clear();

    UpdateEntryNames();

    return true;
}

AbstractFilePtr PackagePhysfs::OpenFile(const String& fileName)
{
    // Quit if file doesn't exists in the package.
    if (!Exists(fileName))
        return {};

    PhysfsGuard guard(fileName_.c_str());

    auto fName =  format("{}/{}", fileName_, fileName);
    auto fileEntry = PHYSFS_openRead(fName.c_str());

    if (!fileEntry)
    {
        SE_LOG_ERROR("Can't open: {}", fName);
        PHYSFS_unmount(fileName_.c_str());
        return nullptr;
    }


    uint32_t length = PHYSFS_fileLength(fileEntry);
    uint8_t* buffer = new uint8_t[length];
    SE_LOG_WARNING("check memory leak");

    PHYSFS_read(fileEntry, buffer, 1, length);

    auto file = std::make_shared<MemoryBufferGuard>(buffer, length);
    file->SetName(fileName);

    PHYSFS_close(fileEntry);

    auto fullPathSize = fileName_.size();
    for (auto& e : entries_)
    {
        if (fullPathSize > e.size())
            continue;
    
        e = e.substr(fullPathSize);// replaced(fileName_ + "/", "");
    }

    // PHYSFS_unmount(fileName_.c_str());
    // PHYSFS_deinit();

    // free buffer by MemoryBuffer,  delete[] buffer; 
    return file;
}

void enumerateFiles(const std::string& dir, StringVector& fileList) {

    static auto enumerateDirectories = [](void* data, const char *origdir, const char* filename) -> PHYSFS_EnumerateCallbackResult
    {
        StringVector* fileList = static_cast<StringVector*>(data);

        Se::String subDir = format("{}/{}", origdir, filename);
        enumerateFiles(subDir, *fileList);
        fileList->emplace_back(subDir);
        return PHYSFS_EnumerateCallbackResult::PHYSFS_ENUM_OK; // Continue enumeration
    };

    // Enumerate directories in the current directory
    PHYSFS_enumerate(dir.c_str(), enumerateDirectories, &fileList);
}

void PackagePhysfs::UpdateEntryNames()
{
    entries_.clear();

    PhysfsGuard guard(fileName_.c_str());

    enumerateFiles(fileName_.c_str(), entries_);

    for (auto& e : entries_)
    {
        String replaced = e.substr(fileName_.size());// replaced(fileName_ + "/", "");
        if (replaced[0] == '/')
            replaced = replaced.substr(1);

        e = replaced;
    }
}

std::vector<String> PackagePhysfs::GetEntryNames() const
{
    return entries_;
}

/// Check if a file exists within the package file. This will be case-insensitive on Windows and case-sensitive on other platforms.
bool PackagePhysfs::Exists(const String& fileName) const
{
    bool found = std::find(entries_.begin(), entries_.end(), fileName) != entries_.end();

    #ifdef _WIN32
        // On Windows perform a fallback case-insensitive search
        if (!found)
        {
            for (auto i = entries_.begin(); i != entries_.end(); ++i)
            {
                if (!i->first.comparei(fileName))
                {
                    found = true;
                    break;
                }
            }
        }
    #endif
    
    return found;
}

bool PackagePhysfs::Delete(const std::vector<String>& files)
{
    // auto zip = zip_open(fileName_.c_str(), 0, 'd');

    // for (auto file : files)
    // {
    //     zip_entry_open(zip, file.c_str());
    //     std::size_t entryIndex = zip_entry_index(zip);
    //     zip_entry_close(zip);

    //     zip_entries_deletebyindex(zip, &entryIndex, 1);
    // }

    // zip_close(zip);

    UpdateEntryNames();

    return true;
}

// PackagePhysfsOutput ------------------------------

bool PackagePhysfsOutput::Addfile(const String& fileName, bool overrideExist)
{
    File file;

    if (!file.Open(fileName, FileMode::FILE_READ))
        return false;

    auto size = file.GetSize();
    char* buffer = new char[size];

    if (file.Read(buffer, size) != size)
        return false;


    bool isOk = AddFile(fileName, buffer, size, overrideExist);

    delete[] buffer;

    return isOk;
}

bool PackagePhysfsOutput::AddFile(const String& fileName, const char* data, std::size_t size, bool overrideExist)
{
    if (!data || !size)
        return false;

    // auto zip = zip_open(fileName_.c_str(), ZIP_DEFAULT_COMPRESSION_LEVEL, 'a');

    // zip_entry_open(zip, fileName.c_str());
    // zip_entry_write(zip, data, size);
    // zip_entry_close(zip);

    // zip_close(zip);

    UpdateEntryNames();

    return true;
}

} // namespace Se


