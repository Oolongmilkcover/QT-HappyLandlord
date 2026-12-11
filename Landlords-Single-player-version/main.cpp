#include "gamepanel.h"
#include "cards.h"
#include <QApplication>
#include "loading.h"
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QResource>
#include <QStringList>

// 单机版的图片/音乐等资源没有编译进 exe，而是打包在 resource.rcc 中。
// 依次在 exe 所在目录、当前工作目录查找，避免因为启动时的工作目录不同
// 导致 :/images 下的资源全部加载失败、界面空白。
static bool registerAppResources()
{
    const QString fileName = QStringLiteral("resource.rcc");

    QStringList candidates;
    // 1. 和 exe 放在一起（构建后 qmake 会自动复制，发布时也应如此布局）
    candidates << QCoreApplication::applicationDirPath() + QLatin1Char('/') + fileName;
    // 2. 当前工作目录（例如直接双击 exe 或从命令行启动）
    candidates << QDir::currentPath() + QLatin1Char('/') + fileName;

    for (const QString& candidate : candidates) {
        const QString path = QDir::cleanPath(candidate);
        if (!QFileInfo::exists(path)) {
            continue;
        }
        if (QResource::registerResource(path)) {
            qInfo() << "已加载资源文件:" << path;
            return true;
        }
        qWarning() << "资源文件注册失败:" << path;
    }
    return false;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    qRegisterMetaType<Cards>("Cards&"); // 注册非 const 引用

    if (!registerAppResources()) {
        QMessageBox::critical(nullptr, QStringLiteral("资源加载失败"),
                              QStringLiteral("未找到 resource.rcc。\n\n"
                                             "请把 resource.rcc 复制到程序所在目录后再运行。"));
        return 1;
    }

    Loading w;
    w.show();
    return a.exec();
}
