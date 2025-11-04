#ifndef FILE_H
#define FILE_H

#include "protocol.h"
#include "sharefile.h"
#include <QListWidget>
#include <QWidget>

namespace Ui {
class File;
}

class File : public QWidget
{
    Q_OBJECT

public:
    explicit File(QWidget *parent = nullptr);
    ~File();
    QString strUserPath;
    QString strCurPath;
    QList<FileInfo*> m_pFileList;
    QString m_strMvSrcPath;
    QString m_strMvName;
    QString m_strUploadSrcPath;
    ShareFile *m_pShareFile;
    QString m_strShareFileName;
    void flushfile();
    void uploadFile();
    void updateFile_LW(QList<FileInfo*>pFileList);
private slots:
    void on_mkdir_PB_clicked();
    void on_flush_PB_clicked();
    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
    void on_return_PB_clicked();
    void on_mv_PB_clicked();
    void on_upload_PB_clicked();
    void errorBox(const QString strErrorMsg);

    void on_share_PB_clicked();

private:
    Ui::File *ui;
};

#endif // FILE_H
