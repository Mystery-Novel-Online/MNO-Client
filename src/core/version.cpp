#include "version.h"

namespace mnn::core
{
  constexpr VersionNumber kVersionNumber{2, 0, 2};
  constexpr auto kPostVersion = "b07db01";

  QString VersionNumber::toString() const
  {
    return QString("%1.%2.%3").arg(release).arg(major).arg(minor);
  }

  bool VersionNumber::operator==(const VersionNumber &other) const
  {
    return release == other.release && major == other.major;
  }

  bool VersionNumber::operator<(const VersionNumber &other) const
  {
    return release < other.release || (release == other.release && major < other.major);
  }

  bool VersionNumber::operator>(const VersionNumber &other) const
  {
    return release > other.release || (release == other.release && major > other.major);
  }

  mnn::core::VersionNumber clientVersion()
  {
    return mnn::core::kVersionNumber;
  }

  QString versionString()
  {
    return mnn::core::kVersionNumber.toString() + mnn::core::kPostVersion;
  }

  QString get_resource_file_text(QString filename)
  {
    QString data;

    QFile file(filename);
    if(!file.open(QIODevice::ReadOnly))
    {
      return "";
    }
    data = file.readAll();
    file.close();
    return data;
  }

  QString aboutHtml()
  {
    const QString branch = get_resource_file_text(":/res/git/git_branch.txt");
    const QString hash = get_resource_file_text(":/res/git/git_hash.txt");

    QString msg = QString("<h2>Mystery Novel Network</h2>"
                          "version: %1"
                          "<p><b>Source code:</b> "
                          "<a href='https://github.com/Mystery-Novel-Online/MNO-Client'>"
                          "https://github.com/Mystery-Novel-Online/MNO-Client</a>"
                          "<p><b>Development:</b><br>"
                          "Cerapter, Elf, Iuvee, Tricky Leifa, Keightiie"
                          "<p>Based on Attorney Online 2:<br>"
                          "<a href='https://github.com/AttorneyOnline/AO2-Client'>"
                          "https://github.com/AttorneyOnline/AO2-Client</a>"
                          "<p>Running on Qt version %2 with the BASS %3 audio engine.<br>"
                          "APNG plugin loaded: %4"
                          "<p>Built on %5 %6<br>%7<br>%8")
                      .arg(versionString())
                      .arg(QLatin1String(QT_VERSION_STR))
                      .arg(QLatin1String(BASSVERSIONTEXT))
                      .arg(QImageReader::supportedImageFormats().contains("apng") ? "Yes" : "No")
                      .arg(QLatin1String(__DATE__))
                      .arg(QLatin1String(__TIME__))
                      .arg(branch.isEmpty() ? "No git branch information." : "Branch: " + branch)
                      .arg(hash.isEmpty() ? "No git hash information." : "Commit: " + hash);
    return msg;
  }


}
