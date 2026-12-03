#pragma once
class VersionNumber;

namespace mnn::core
{

struct VersionNumber
{
public:
  int release = 0;
  int major = 0;
  int minor = 0;

  QString toString() const;

  bool operator==(const VersionNumber &other) const;
  bool operator>(const VersionNumber &other) const;
  bool operator<(const VersionNumber &other) const;
};

enum class VersionStatus
{
  Ok,
  NotCompatible,
  ClientOutdated,
  ServerOutdated,
};

/// Builds an about message with the version of the client and some git details regarding the branch and commit hash.
/// @returns A string containing the about message displayed in settings.
[[nodiscard]] QString aboutHtml();
[[nodiscard]] VersionNumber clientVersion();
[[nodiscard]] QString versionString();

}



