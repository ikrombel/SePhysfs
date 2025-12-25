#pragma once

#include <unordered_map>

#include <Se/StringHash.hpp>
#include <Se/IO/File.h>
#include <Se/IO/FileSystem.h>

#include <Se/IO/Package.h>

struct zip_t;

namespace Se
{
    
class PackagePhysfs : public Package
{
public:
    PackagePhysfs();

    PackagePhysfs(const String& zipName, unsigned startOffset = 0);

    virtual ~PackagePhysfs();

    AbstractFilePtr OpenFile(const String& fileName);

    // void Scan(std::vector<String>& result, const String& pathName, 
    //         const String& filter, ScanFlags flags) const;


    std::vector<String> GetEntryNames() const override;

        /// Check if a file exists within the package file. This will be case-insensitive on Windows and case-sensitive on other platforms.
    bool Exists(const String& entryName) const;

    bool Delete(const std::vector<String>& files);

protected:

    void UpdateEntryNames();

    bool Open(const String& zipName, bool readMode = true);
    
    String fileName_;

    StringVector entries_;

    //zip_t* zip_;

    char mode_;
    
    //bool changed_{0};

};

class PackagePhysfsOutput : public PackagePhysfs
{
public:

    PackagePhysfsOutput(const String& zipName)
    {
        PackagePhysfs::Open(zipName, false);
    }

    virtual ~PackagePhysfsOutput() = default;

    bool Open(const String& zipName) {
        return PackagePhysfs::Open(zipName, false); }

    bool Addfile(const String& fileName, bool overrideExist = true);

    bool AddFile(const String& fileName, const char* data, std::size_t size, bool overrideExist = true);
};

} // namespace Se
