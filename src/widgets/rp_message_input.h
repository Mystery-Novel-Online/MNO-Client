#ifndef RP_MESSAGE_INPUT_H
#define RP_MESSAGE_INPUT_H

#include <QTextEdit>
#include <QMap>
#include <QVector>
#include <QChar>
#include <QVariantList>
#include "encoding/binary_encoding.h"
#include <qtextdocumentfragment.h>
#include "dialogue/DialogueCues.h"

class QTextCursor;
class QTextCharFormat;
class QTextImageFormat;
class QKeyEvent;



class RPMessageInput : public QTextEdit
{
  Q_OBJECT

public:
  RPMessageInput(QWidget *parent = nullptr);

  // Public API
  void reloadHighlights();
  void setMaxLength(int length);
  void addTag(CueType type, QVariantList arguments);

  QString text() const;
  QVector<MessageTag> getTags();
  void clearTags();
  int maxLength();

protected:
  QMimeData * createMimeDataFromSelection() const override {
    QTextCursor cursor = textCursor();

    if(!cursor.hasSelection())
      return nullptr;

    QString output;

    int start = cursor.selectionStart();
    int end   = cursor.selectionEnd();

    QTextCursor walker(document());
    walker.setPosition(start);

    while(walker.position() < end)
    {
      walker.movePosition(QTextCursor::NextCharacter, QTextCursor::KeepAnchor);
      QTextCharFormat fmt = walker.charFormat();

      if(fmt.isImageFormat())
      {
        QTextImageFormat imgFmt = fmt.toImageFormat();

        int targetTagId = imgFmt.property(QTextFormat::UserProperty).toInt();
        if(m_tags.contains(targetTagId))
        {
          MessageTag tag = m_tags[targetTagId];
          QVariantList tagArguments = engine::encoding::BinaryEncoder::decodeBase64(tag.value);

          QString tagType = "";
          switch((CueType)tagArguments.at(0).toInt())
          {
          case CueType::Flip:
              output += "<flip>";
              break;

          case CueType::FlipV:
            output += "<flipv>";
            break;

          case CueType::PlayOnce:
            output += "<po>";
            break;

          case CueType::Hide:
              output += "<hide>";
              break;

            case CueType::NewLine:
              output += "<nl>";
              break;

            case CueType::Speed:
              output += "<speed:"+ QString::number(tagArguments.at(1).toInt()) +">";
              break;

            case CueType::Wait:
              output += "<wait:"+ QString::number(tagArguments.at(1).toInt()) +">";
              break;

            case CueType::MusicChange:
              output += "<music:"+ tagArguments.at(1).toString() +">";
              break;

            case CueType::SoundEffect:
              output += "<sfx:"+ tagArguments.at(1).toString() +">";
              break;

            case CueType::PlaySequence:
              output += "<anim:"+ tagArguments.at(1).toString() +">";
              break;

            case CueType::Color:
              output += "<highlight:"+ tagArguments.at(1).toString() +">";
              break;

            case CueType::Size:
              output += "<scale:"+ QString::number(tagArguments.at(1).toDouble()) +">";
              break;

            case CueType::SizeEnd:
              output += "</scale>";
              break;

            case CueType::ColorEnd:
              output += "</highlight>";
              break;

            case CueType::Layer:
              output += "<layer:"+ tagArguments.at(1).toString() +":" + tagArguments.at(2).toString() +">";
              break;

            case CueType::Blip:
              output += "<blip:"+ tagArguments.at(1).toString() +">";
              break;

            case CueType::Tint:
              output += "<tint:"+ tagArguments.at(1).toString() +">";
              break;

          default:
            break;
          }
        }

      } else {
        output += walker.selectedText();
      }

      walker.setPosition(walker.position());
    }

    auto *mime = new QMimeData();
    mime->setText(output);

    QByteArray orig;
    QDataStream stream(&orig, QIODevice::WriteOnly);
    cursor.selection().toHtml().toUtf8();
    mime->setData("application/x-rpmessage", output.toUtf8());

    return mime;
  }

signals:
  void returnPressed();

protected:
  void keyPressEvent(QKeyEvent *e) override;

private slots:
  void handleTextChanged();

private:
  // Tag helpers
  QTextImageFormat createTagFormat(CueType tagType);

  // Highlighting logic
  void applyHighlighting(const QString& text);
  bool closeHighlight(QChar c, QTextCursor& cursor, QList<QTextCharFormat>& formatStack);
  bool openHighlight(QChar c, QTextCursor& cursor, QList<QTextCharFormat>& formatStack);

  // Tag + highlight data
  QMap<int, MessageTag> m_tags = {};
  QVector<ThemeMessageHighlight> m_highlights;
  QVector<ThemeMessageHighlight> m_highlightQueue = {};
  QVector<QChar> m_openingCharacters = {};

  int m_maxLength = 256;
};


#endif // RP_MESSAGE_INPUT_H
