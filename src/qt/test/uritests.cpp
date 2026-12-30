// Copyright (c) 2009-2018 The Bitcoin Core developers
// Copyright (c) 2024-present COINWOW Developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <qt/test/uritests.h>

#include <qt/guiutil.h>
#include <qt/walletmodel.h>

#include <QUrl>

void URITests::uriTests()
{
    SendCoinsRecipient rv;
    QUrl uri;
    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?req-dontexist="));
    QVERIFY(!GUIUtil::parseCOINWOWURI(uri, &rv));

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?dontexist="));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.label == QString());
    QVERIFY(rv.amount == 0);

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?label=Wikipedia Example Address"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.label == QString("Wikipedia Example Address"));
    QVERIFY(rv.amount == 0);

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=0.001"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.label == QString());
    QVERIFY(rv.amount == 100000);

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=1.001"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.label == QString());
    QVERIFY(rv.amount == 100100000);

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=100&label=Wikipedia Example"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.amount == 10000000000LL);
    QVERIFY(rv.label == QString("Wikipedia Example"));

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?message=Wikipedia Example Address"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.label == QString());

    QVERIFY(GUIUtil::parseCOINWOWURI("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?message=Wikipedia Example Address", &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.label == QString());

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?req-message=Wikipedia Example Address"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));

    // Commas in amounts are not allowed.
    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=1,000&label=Wikipedia Example"));
    QVERIFY(!GUIUtil::parseCOINWOWURI(uri, &rv));

    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=1,000.0&label=Wikipedia Example"));
    QVERIFY(!GUIUtil::parseCOINWOWURI(uri, &rv));

    // There are two amount specifications. The last value wins.
    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=100&amount=200&label=Wikipedia Example"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.amount == 20000000000LL);
    QVERIFY(rv.label == QString("Wikipedia Example"));

    // The first amount value is correct. However, the second amount value is not valid. Hence, the URI is not valid.
    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=100&amount=1,000&label=Wikipedia Example"));
    QVERIFY(!GUIUtil::parseCOINWOWURI(uri, &rv));

    // Test label containing a question mark ('?').
    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=100&label=?"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.amount == 10000000000LL);
    QVERIFY(rv.label == QString("?"));

    // Escape sequences are not supported.
    uri.setUrl(QString("coinwow:175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W?amount=100&label=%3F"));
    QVERIFY(GUIUtil::parseCOINWOWURI(uri, &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.amount == 10000000000LL);
    QVERIFY(rv.label == QString("%3F"));

    // Web payment link shared with the COINWOW mobile apps.
    QVERIFY(GUIUtil::parseCOINWOWURI("https://app.coinwow.ca/pay?to=175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W&amount=1.5&label=Caf%C3%A9", &rv));
    QVERIFY(rv.address == QString("175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W"));
    QVERIFY(rv.amount == 150000000LL);
    QVERIFY(rv.label == QString("Café"));

    QVERIFY(GUIUtil::parseCOINWOWURI("https://app.coinwow.ca/pay?to=175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W", &rv));
    QVERIFY(rv.amount == 0);

    // Wrong host, wrong scheme, wrong path, missing address, unknown req- parameter: refused.
    QVERIFY(!GUIUtil::parseCOINWOWURI("https://evil.example/pay?to=175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W", &rv));
    QVERIFY(!GUIUtil::parseCOINWOWURI("http://app.coinwow.ca/pay?to=175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W", &rv));
    QVERIFY(!GUIUtil::parseCOINWOWURI("https://app.coinwow.ca/other?to=175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W", &rv));
    QVERIFY(!GUIUtil::parseCOINWOWURI("https://app.coinwow.ca/pay", &rv));
    QVERIFY(!GUIUtil::parseCOINWOWURI("https://app.coinwow.ca/pay?to=175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W&req-x=1", &rv));
    QVERIFY(!GUIUtil::parseCOINWOWURI("https://user@app.coinwow.ca/pay?to=175tWpb8K1S7NmH4Zx6rewF9WQrcZv245W", &rv));
}
