/*
 * KTechLab: An IDE for microcontrollers and electronics
 * Copyright 2018  Zoltan Padrah <zoltan_padrah@users.sf.net>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License or (at your option) version 3 or any later version
 * accepted by the membership of KDE e.V. (or its successor approved
 * by the membership of KDE e.V.), which shall act as a proxy
 * defined in Section 14 of version 3 of the license.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "../src/ktechlab.h"
#include "config.h"
#include "docmanager.h"
#include "simulator.h"
#include "electronics/circuitdocument.h"

#include <KAboutData>
#include <KLocalizedString>

#include <QDebug>
#include <QDirListing>
#include <QTest>
#include <QTemporaryFile>
#include <QApplication>
#include <QCommandLineParser>

#include <ktechlab_version.h>


class KtlTestsAppFixture : public QObject {
    Q_OBJECT

public:
    KTechlab *ktechlab;

private Q_SLOTS:
    void initTestCase() {
        ktechlab = new KTechlab;

    }
    void cleanupTestCase() {
        delete ktechlab;
        ktechlab = nullptr;
    }

    void testDocumentOpen() {
        DocManager::self()->closeAll();
        QCOMPARE( DocManager::self()->m_documentList.size(), 0);
        QFile exFile(SRC_TESTS_DATA_DIR "test-document-draw-1.circuit");
        QUrl exUrl = QUrl::fromLocalFile(exFile.fileName());
        qDebug() << "open example: " << exUrl;
        DocManager::self()->openURL(exUrl, nullptr);
        QCOMPARE( DocManager::self()->m_documentList.size(), 1);
        Document *doc = DocManager::self()->m_documentList.first();
        QVERIFY( doc != nullptr );
        QCOMPARE( doc->type(), Document::dt_circuit );
        CircuitDocument *circDoc = static_cast<CircuitDocument*>( doc );
        QVERIFY( circDoc != nullptr );
        QVERIFY( circDoc->m_canvas );
        qDebug() << "item list size " << circDoc->m_itemList.size();

        //QRect saveArea = circDoc->m_canvas->rect();   // is empty
        QRect resizeArea(0, -500, 400, 1080);
        qDebug() << " resizeArea " << resizeArea;
        circDoc->m_canvas->resize(resizeArea);

        QRect saveArea(-500, -500, 1040, 1080);
        qDebug() << "save area " << saveArea;
        QPixmap *outputImage = new QPixmap( saveArea.size() );
        outputImage->fill(Qt::green);

        circDoc->exportToImageDraw(saveArea, *outputImage);

        QImage img = dynamic_cast<QPixmap*>(outputImage)->toImage();
        img = img.copy();
        QTemporaryFile imgFile("testDocumentOpen_output_XXXXXX.png");
        imgFile.setAutoRemove(false);
        const bool openIsSuccess = imgFile.open();
        if (!openIsSuccess) {
            QCOMPARE(openIsSuccess, true);
            return; // note: this will leak outputImage; test fails anyway
        }
        qDebug() << "imgFile.fileName() = " << imgFile.fileName();
        bool saveResult = img.save(imgFile.fileName());
        QCOMPARE( saveResult, true );

        delete outputImage;

        DocManager::self()->closeAll();
        QCOMPARE( DocManager::self()->m_documentList.size(), 0);
    }

    void testCircuitExamples() {
        DocManager::self()->closeAll();
        QFETCH(QString, filename);
        Document *doc = DocManager::self()->openURL(QUrl::fromLocalFile(filename), nullptr);
        QVERIFY( doc != nullptr );
        QCOMPARE( doc->type(), Document::dt_circuit );
        CircuitDocument *circDoc = static_cast<CircuitDocument*>( doc );
        circDoc->requestAssignCircuits();
        QTest::qWait(1);
        Simulator::self()->step();
        circDoc->calculateConnectorCurrents();
        // TODO: Add an API or something to actually check them..
        DocManager::self()->closeAll();
        QCOMPARE( DocManager::self()->m_documentList.size(), 0);
    }

    void testCircuitExamples_data() {
        QTest::addColumn<QString>("filename");
        using F = QDirListing::IteratorFlag;
        QDirListing dirList(SRC_EXAMPLES_DIR, QStringList{"*.circuit"}, F::FilesOnly | F::Recursive);
        for (const auto &dirEntry : dirList) {
            QTest::newRow(dirEntry.fileName().toStdString().c_str()) << dirEntry.filePath();
        }
    };

    void testCircuitOpenAndClose() {
        DocManager::self()->closeAll();
        Simulator::self()->slotSetSimulating(true);
        QString example1(SRC_EXAMPLES_DIR "basic/switched-capacitor.circuit");
        QString example2(SRC_EXAMPLES_DIR "basic/switched-inductor.circuit");
        CircuitDocument* circDoc = qobject_cast<CircuitDocument*>(DocManager::self()->openURL(QUrl::fromLocalFile(example1), nullptr));
        QVERIFY(circDoc);
        circDoc->requestAssignCircuits();
        QTest::qWait(100);
        DocManager::self()->closeAll();
        QCOMPARE( DocManager::self()->m_documentList.size(), 0);
        circDoc = qobject_cast<CircuitDocument*>(DocManager::self()->openURL(QUrl::fromLocalFile(example2), nullptr));
        QVERIFY(circDoc);
        QTest::qWait(100);;
        DocManager::self()->closeAll();
        QCOMPARE( DocManager::self()->m_documentList.size(), 0);
        Simulator::self()->slotSetSimulating(false);
    }
};

QTEST_MAIN(KtlTestsAppFixture)
#include "tests_app.moc"
