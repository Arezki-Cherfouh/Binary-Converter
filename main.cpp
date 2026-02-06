#include <QApplication>
#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFont>
#include <QRegularExpression>
#include <QPalette>
#include <QTextEdit>
#include <QClipboard>
#include <limits>

// Helper functions for unlimited length number conversions
QString decimalToBinary(const QString &decimal) {
    if (decimal == "0") return "0";
    
    QString result;
    QString num = decimal;
    
    // Manual division by 2
    while (num != "0") {
        int remainder = 0;
        QString quotient;
        
        for (int i = 0; i < num.length(); i++) {
            int digit = num[i].digitValue();
            int current = remainder * 10 + digit;
            
            if (!quotient.isEmpty() || current / 2 > 0) {
                quotient += QString::number(current / 2);
            }
            remainder = current % 2;
        }
        
        result = QString::number(remainder) + result;
        num = quotient.isEmpty() ? "0" : quotient;
    }
    
    return result;
}

QString decimalToHex(const QString &decimal) {
    if (decimal == "0") return "0";
    
    QString result;
    QString num = decimal;
    const char hexChars[] = "0123456789ABCDEF";
    
    // Manual division by 16
    while (num != "0") {
        int remainder = 0;
        QString quotient;
        
        for (int i = 0; i < num.length(); i++) {
            int digit = num[i].digitValue();
            int current = remainder * 10 + digit;
            
            if (!quotient.isEmpty() || current / 16 > 0) {
                quotient += QString::number(current / 16);
            }
            remainder = current % 16;
        }
        
        result = QString(hexChars[remainder]) + result;
        num = quotient.isEmpty() ? "0" : quotient;
    }
    
    return result;
}

QString binaryToDecimal(const QString &binary) {
    if (binary == "0") return "0";
    
    QString result = "0";
    
    // Manual multiplication and addition
    for (QChar bit : binary) {
        // Multiply result by 2
        int carry = 0;
        QString temp;
        
        for (int i = result.length() - 1; i >= 0; i--) {
            int digit = result[i].digitValue();
            int product = digit * 2 + carry;
            temp = QString::number(product % 10) + temp;
            carry = product / 10;
        }
        
        if (carry > 0) {
            temp = QString::number(carry) + temp;
        }
        
        result = temp;
        
        // Add bit value
        if (bit == '1') {
            carry = 1;
            temp = "";
            
            for (int i = result.length() - 1; i >= 0; i--) {
                int digit = result[i].digitValue();
                int sum = digit + carry;
                temp = QString::number(sum % 10) + temp;
                carry = sum / 10;
            }
            
            if (carry > 0) {
                temp = QString::number(carry) + temp;
            }
            
            result = temp;
        }
    }
    
    return result;
}

QString binaryToHex(const QString &binary) {
    // Group by 4 bits and convert each group
    QString result;
    QString padded = binary;
    
    // Pad to multiple of 4
    while (padded.length() % 4 != 0) {
        padded = "0" + padded;
    }
    
    const char hexChars[] = "0123456789ABCDEF";
    
    for (int i = 0; i < padded.length(); i += 4) {
        QString group = padded.mid(i, 4);
        int value = group.toInt(nullptr, 2);
        result += hexChars[value];
    }
    
    // Remove leading zeros
    while (result.length() > 1 && result[0] == '0') {
        result = result.mid(1);
    }
    
    return result;
}

QString hexToDecimal(const QString &hex) {
    if (hex == "0") return "0";
    
    QString result = "0";
    
    // Manual multiplication and addition
    for (QChar ch : hex) {
        int value = ch.isDigit() ? ch.digitValue() : (ch.toLatin1() - 'A' + 10);
        
        // Multiply result by 16
        int carry = 0;
        QString temp;
        
        for (int i = result.length() - 1; i >= 0; i--) {
            int digit = result[i].digitValue();
            int product = digit * 16 + carry;
            temp = QString::number(product % 10) + temp;
            carry = product / 10;
        }
        
        while (carry > 0) {
            temp = QString::number(carry % 10) + temp;
            carry /= 10;
        }
        
        result = temp;
        
        // Add hex digit value
        carry = value;
        temp = "";
        
        for (int i = result.length() - 1; i >= 0; i--) {
            int digit = result[i].digitValue();
            int sum = digit + carry;
            temp = QString::number(sum % 10) + temp;
            carry = sum / 10;
        }
        
        if (carry > 0) {
            temp = QString::number(carry) + temp;
        }
        
        result = temp;
    }
    
    return result;
}

QString hexToBinary(const QString &hex) {
    QString result;
    
    for (QChar ch : hex) {
        int value = ch.isDigit() ? ch.digitValue() : (ch.toLatin1() - 'A' + 10);
        QString binary = QString::number(value, 2);
        
        // Pad to 4 bits
        while (binary.length() < 4) {
            binary = "0" + binary;
        }
        
        result += binary;
    }
    
    // Remove leading zeros
    while (result.length() > 1 && result[0] == '0') {
        result = result.mid(1);
    }
    
    return result;
}

class BinaryConverter : public QWidget {
    Q_OBJECT
    
    QLineEdit *decimalInput, *binaryInput, *hexInput, *asciiInput;
    QTextEdit *textInput;
    QLabel *statusLabel;
    
public:
    BinaryConverter(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowTitle("Binary ⇄ Decimal Converter");
        setWindowIcon(QIcon("icon.png"));
        setMinimumWidth(450);
        
        // Dark Mode Styling with dark window frame
        setAttribute(Qt::WA_TranslucentBackground, false);
        setStyleSheet(R"(
            QWidget { 
                background: #1e1e1e; 
                color: #e0e0e0;
            }
            QLineEdit, QTextEdit {
                background: #2d2d2d;
                border: 2px solid #3e3e3e;
                border-radius: 8px;
                padding: 12px;
                font-size: 16px;
                color: #e0e0e0;
            }
            QLineEdit:focus, QTextEdit:focus {
                border: 2px solid #4CAF50;
            }
            QLabel#title {
                color: #e0e0e0;
                font-weight: bold;
            }
            QLabel#status {
                color: #9e9e9e;
                font-size: 12px;
            }
            QPushButton {
                background: #4CAF50;
                color: white;
                border: none;
                border-radius: 6px;
                padding: 8px 16px;
                font-weight: bold;
                min-width: 60px;
            }
            QPushButton:hover {
                background: #45a049;
            }
            QPushButton:pressed {
                background: #3d8b40;
            }
            QPushButton#copyBtn {
                background: #2196F3;
                padding: 6px 12px;
                min-width: 50px;
            }
            QPushButton#copyBtn:hover {
                background: #1976D2;
            }
        )");
        
        auto *layout = new QVBoxLayout(this);
        layout->setSpacing(15);
        layout->setContentsMargins(25, 25, 25, 25);
        
        // Title
        auto *title = new QLabel("🔢 Binary Converter");
        title->setObjectName("title");
        title->setAlignment(Qt::AlignCenter);
        QFont titleFont = title->font();
        titleFont.setPointSize(20);
        title->setFont(titleFont);
        layout->addWidget(title);
        
        // Decimal section
        auto *decLabel = new QLabel("Decimal:");
        decLabel->setObjectName("title");
        layout->addWidget(decLabel);
        
        auto *decLayout = new QHBoxLayout();
        decimalInput = new QLineEdit();
        decimalInput->setPlaceholderText("Enter decimal number (e.g., 42, -128)");
        connect(decimalInput, &QLineEdit::textChanged, this, &BinaryConverter::onDecimalChanged);
        decLayout->addWidget(decimalInput);
        
        auto *decCopyBtn = new QPushButton("📋");
        decCopyBtn->setObjectName("copyBtn");
        decCopyBtn->setToolTip("Copy decimal");
        connect(decCopyBtn, &QPushButton::clicked, [this]() { copyToClipboard(decimalInput->text()); });
        decLayout->addWidget(decCopyBtn);
        layout->addLayout(decLayout);
        
        // Hexadecimal section
        auto *hexLabel = new QLabel("Hexadecimal:");
        hexLabel->setObjectName("title");
        layout->addWidget(hexLabel);
        
        auto *hexLayout = new QHBoxLayout();
        hexInput = new QLineEdit();
        hexInput->setPlaceholderText("Enter hex (e.g., 2A, 0xFF, -80)");
        connect(hexInput, &QLineEdit::textChanged, this, &BinaryConverter::onHexChanged);
        hexLayout->addWidget(hexInput);
        
        auto *hexCopyBtn = new QPushButton("📋");
        hexCopyBtn->setObjectName("copyBtn");
        hexCopyBtn->setToolTip("Copy hex");
        connect(hexCopyBtn, &QPushButton::clicked, [this]() { copyToClipboard(hexInput->text()); });
        hexLayout->addWidget(hexCopyBtn);
        layout->addLayout(hexLayout);
        
        // ASCII section
        auto *asciiLabel = new QLabel("ASCII Character:");
        asciiLabel->setObjectName("title");
        layout->addWidget(asciiLabel);
        
        auto *asciiLayout = new QHBoxLayout();
        asciiInput = new QLineEdit();
        asciiInput->setPlaceholderText("Enter character (e.g., A, @, 5)");
        asciiInput->setMaxLength(1);
        connect(asciiInput, &QLineEdit::textChanged, this, &BinaryConverter::onAsciiChanged);
        asciiLayout->addWidget(asciiInput);
        
        auto *asciiCopyBtn = new QPushButton("📋");
        asciiCopyBtn->setObjectName("copyBtn");
        asciiCopyBtn->setToolTip("Copy ASCII");
        connect(asciiCopyBtn, &QPushButton::clicked, [this]() { copyToClipboard(asciiInput->text()); });
        asciiLayout->addWidget(asciiCopyBtn);
        layout->addLayout(asciiLayout);
        
        // Text conversion section
        auto *textLabel = new QLabel("Text Conversion:");
        textLabel->setObjectName("title");
        layout->addWidget(textLabel);
        
        auto *textLayout = new QHBoxLayout();
        textInput = new QTextEdit();
        textInput->setPlaceholderText("Enter text to convert to binary/hex");
        textInput->setMaximumHeight(80);
        connect(textInput, &QTextEdit::textChanged, this, &BinaryConverter::onTextChanged);
        textLayout->addWidget(textInput);
        
        auto *textCopyBtn = new QPushButton("📋");
        textCopyBtn->setObjectName("copyBtn");
        textCopyBtn->setToolTip("Copy text");
        connect(textCopyBtn, &QPushButton::clicked, [this]() { copyToClipboard(textInput->toPlainText()); });
        textLayout->addWidget(textCopyBtn, 0, Qt::AlignTop);
        layout->addLayout(textLayout);
        
        // Binary section (at bottom)
        auto *binLabel = new QLabel("Binary:");
        binLabel->setObjectName("title");
        layout->addWidget(binLabel);
        
        auto *binLayout = new QHBoxLayout();
        binaryInput = new QLineEdit();
        binaryInput->setPlaceholderText("Enter binary (e.g., 101010, -10000000)");
        connect(binaryInput, &QLineEdit::textChanged, this, &BinaryConverter::onBinaryChanged);
        binLayout->addWidget(binaryInput);
        
        auto *binCopyBtn = new QPushButton("📋");
        binCopyBtn->setObjectName("copyBtn");
        binCopyBtn->setToolTip("Copy binary");
        connect(binCopyBtn, &QPushButton::clicked, [this]() { copyToClipboard(binaryInput->text()); });
        binLayout->addWidget(binCopyBtn);
        layout->addLayout(binLayout);
        
        // Button row
        auto *btnLayout = new QHBoxLayout();
        auto *clearBtn = new QPushButton("Clear");
        connect(clearBtn, &QPushButton::clicked, this, &BinaryConverter::clear);
        btnLayout->addWidget(clearBtn);
        layout->addLayout(btnLayout);
        
        // Status label
        statusLabel = new QLabel();
        statusLabel->setObjectName("status");
        statusLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(statusLabel);
        
        layout->addStretch();
    }
    
private slots:
    void onDecimalChanged(const QString &text) {
        if (text.isEmpty()) {
            binaryInput->blockSignals(true);
            binaryInput->clear();
            binaryInput->blockSignals(false);
            hexInput->blockSignals(true);
            hexInput->clear();
            hexInput->blockSignals(false);
            asciiInput->blockSignals(true);
            asciiInput->clear();
            asciiInput->blockSignals(false);
            statusLabel->clear();
            return;
        }
        
        // Edge case: handle spaces, leading zeros
        QString cleaned = text.trimmed();
        
        // Check if negative
        bool isNegative = cleaned.startsWith('-');
        if (isNegative) {
            cleaned = cleaned.mid(1);
        }
        
        // Validate decimal input (only digits)
        QRegularExpression decRegex("^[0-9]+$");
        if (!decRegex.match(cleaned).hasMatch()) {
            statusLabel->setText("⚠️ Invalid decimal number");
            statusLabel->setStyleSheet("color: #e74c3c;");
            return;
        }
        
        // Convert to binary using QString arithmetic
        QString binary = decimalToBinary(cleaned);
        if (isNegative) {
            binary = "-" + binary;
        }
        
        binaryInput->blockSignals(true);
        binaryInput->setText(binary);
        binaryInput->blockSignals(false);
        
        // Convert to hex
        QString hex = decimalToHex(cleaned);
        if (isNegative) {
            hex = "-" + hex;
        }
        
        hexInput->blockSignals(true);
        hexInput->setText(hex);
        hexInput->blockSignals(false);
        
        // Convert to ASCII if in valid range (only for small numbers)
        if (!isNegative && cleaned.length() <= 3) {
            int num = cleaned.toInt();
            if (num >= 0 && num <= 127) {
                asciiInput->blockSignals(true);
                asciiInput->setText(QString(QChar(num)));
                asciiInput->blockSignals(false);
            } else {
                asciiInput->blockSignals(true);
                asciiInput->clear();
                asciiInput->blockSignals(false);
            }
        } else {
            asciiInput->blockSignals(true);
            asciiInput->clear();
            asciiInput->blockSignals(false);
        }
        
        statusLabel->setText(QString("✓ %1 bits").arg(binary.remove('-').length()));
        statusLabel->setStyleSheet("color: #27ae60;");
    }
    
    void onBinaryChanged(const QString &text) {
        if (text.isEmpty()) {
            decimalInput->blockSignals(true);
            decimalInput->clear();
            decimalInput->blockSignals(false);
            hexInput->blockSignals(true);
            hexInput->clear();
            hexInput->blockSignals(false);
            asciiInput->blockSignals(true);
            asciiInput->clear();
            asciiInput->blockSignals(false);
            textInput->blockSignals(true);
            textInput->clear();
            textInput->blockSignals(false);
            statusLabel->clear();
            return;
        }
        
        // Check if it's a space-separated binary string (for text conversion)
        if (text.contains(' ')) {
            QStringList binaryChars = text.split(' ', Qt::SkipEmptyParts);
            QString resultText;
            bool validText = true;
            
            for (const QString &binChar : binaryChars) {
                QString cleaned = binChar.trimmed();
                if (cleaned.isEmpty()) continue;
                
                // Validate each binary segment
                QRegularExpression binRegex("^[01]+$");
                if (!binRegex.match(cleaned).hasMatch() || cleaned.length() > 16) {
                    validText = false;
                    break;
                }
                
                // Convert to character
                int charCode = cleaned.toInt(nullptr, 2);
                if (charCode > 0 && charCode < 1114112) { // Valid Unicode range
                    resultText += QChar(charCode);
                } else {
                    validText = false;
                    break;
                }
            }
            
            if (validText && !resultText.isEmpty()) {
                textInput->blockSignals(true);
                textInput->setPlainText(resultText);
                textInput->blockSignals(false);
                
                statusLabel->setText(QString("✓ Converted to text: %1 characters").arg(resultText.length()));
                statusLabel->setStyleSheet("color: #27ae60;");
                return;
            }
        }
        
        // Edge case: handle spaces, underscores
        QString cleaned = text.trimmed().remove(' ').remove('_');
        
        // Edge case: handle negative binary
        bool isNegative = cleaned.startsWith('-');
        if (isNegative) {
            cleaned = cleaned.mid(1);
        }
        
        // Edge case: handle 0b prefix
        if (cleaned.startsWith("0b") || cleaned.startsWith("0B")) {
            cleaned = cleaned.mid(2);
        }
        
        // Validate binary input (only 0 and 1)
        QRegularExpression binRegex("^[01]+$");
        if (!binRegex.match(cleaned).hasMatch()) {
            statusLabel->setText("⚠️ Invalid binary (use only 0 and 1)");
            statusLabel->setStyleSheet("color: #e74c3c;");
            return;
        }
        
        // Convert to decimal using QString arithmetic
        QString decimal = binaryToDecimal(cleaned);
        if (isNegative) {
            decimal = "-" + decimal;
        }
        
        decimalInput->blockSignals(true);
        decimalInput->setText(decimal);
        decimalInput->blockSignals(false);
        
        // Convert to hex
        QString hex = binaryToHex(cleaned);
        if (isNegative) {
            hex = "-" + hex;
        }
        
        hexInput->blockSignals(true);
        hexInput->setText(hex);
        hexInput->blockSignals(false);
        
        // Convert to ASCII if in valid range (only for small numbers)
        if (!isNegative && cleaned.length() <= 7) {
            int num = cleaned.toInt(nullptr, 2);
            if (num >= 0 && num <= 127) {
                asciiInput->blockSignals(true);
                asciiInput->setText(QString(QChar(num)));
                asciiInput->blockSignals(false);
            } else {
                asciiInput->blockSignals(true);
                asciiInput->clear();
                asciiInput->blockSignals(false);
            }
        } else {
            asciiInput->blockSignals(true);
            asciiInput->clear();
            asciiInput->blockSignals(false);
        }
        
        statusLabel->setText(QString("✓ %1 bits").arg(cleaned.length()));
        statusLabel->setStyleSheet("color: #27ae60;");
    }
    
    void onHexChanged(const QString &text) {
        if (text.isEmpty()) {
            decimalInput->blockSignals(true);
            decimalInput->clear();
            decimalInput->blockSignals(false);
            binaryInput->blockSignals(true);
            binaryInput->clear();
            binaryInput->blockSignals(false);
            asciiInput->blockSignals(true);
            asciiInput->clear();
            asciiInput->blockSignals(false);
            statusLabel->clear();
            return;
        }
        
        QString cleaned = text.trimmed().remove(' ').remove('_');
        
        bool isNegative = cleaned.startsWith('-');
        if (isNegative) {
            cleaned = cleaned.mid(1);
        }
        
        if (cleaned.startsWith("0x") || cleaned.startsWith("0X")) {
            cleaned = cleaned.mid(2);
        }
        
        QRegularExpression hexRegex("^[0-9A-Fa-f]+$");
        if (!hexRegex.match(cleaned).hasMatch()) {
            statusLabel->setText("⚠️ Invalid hex (use 0-9, A-F)");
            statusLabel->setStyleSheet("color: #e74c3c;");
            return;
        }
        
        // Convert to decimal
        QString decimal = hexToDecimal(cleaned.toUpper());
        if (isNegative) {
            decimal = "-" + decimal;
        }
        
        decimalInput->blockSignals(true);
        decimalInput->setText(decimal);
        decimalInput->blockSignals(false);
        
        // Convert to binary
        QString binary = hexToBinary(cleaned.toUpper());
        if (isNegative) {
            binary = "-" + binary;
        }
        
        binaryInput->blockSignals(true);
        binaryInput->setText(binary);
        binaryInput->blockSignals(false);
        
        // Convert to ASCII if in valid range (only for small numbers)
        if (!isNegative && cleaned.length() <= 2) {
            int num = cleaned.toInt(nullptr, 16);
            if (num >= 0 && num <= 127) {
                asciiInput->blockSignals(true);
                asciiInput->setText(QString(QChar(num)));
                asciiInput->blockSignals(false);
            } else {
                asciiInput->blockSignals(true);
                asciiInput->clear();
                asciiInput->blockSignals(false);
            }
        } else {
            asciiInput->blockSignals(true);
            asciiInput->clear();
            asciiInput->blockSignals(false);
        }
        
        statusLabel->setText(QString("✓ Hex: 0x%1").arg(cleaned.toUpper()));
        statusLabel->setStyleSheet("color: #27ae60;");
    }
    
    void onAsciiChanged(const QString &text) {
        if (text.isEmpty()) {
            decimalInput->blockSignals(true);
            decimalInput->clear();
            decimalInput->blockSignals(false);
            binaryInput->blockSignals(true);
            binaryInput->clear();
            binaryInput->blockSignals(false);
            hexInput->blockSignals(true);
            hexInput->clear();
            hexInput->blockSignals(false);
            statusLabel->clear();
            return;
        }
        
        QChar ch = text.at(0);
        int num = ch.unicode();
        
        decimalInput->blockSignals(true);
        decimalInput->setText(QString::number(num));
        decimalInput->blockSignals(false);
        
        binaryInput->blockSignals(true);
        binaryInput->setText(QString::number(num, 2));
        binaryInput->blockSignals(false);
        
        hexInput->blockSignals(true);
        hexInput->setText(QString::number(num, 16).toUpper());
        hexInput->blockSignals(false);
        
        statusLabel->setText(QString("✓ ASCII: %1 (Dec: %2)").arg(ch).arg(num));
        statusLabel->setStyleSheet("color: #27ae60;");
    }
    
    void onTextChanged() {
        QString text = textInput->toPlainText();
        
        if (text.isEmpty()) {
            binaryInput->blockSignals(true);
            binaryInput->clear();
            binaryInput->blockSignals(false);
            statusLabel->clear();
            return;
        }
        
        QString binary, hex;
        
        for (QChar ch : text) {
            int num = ch.unicode();
            binary += QString::number(num, 2) + " ";
            hex += QString::number(num, 16).toUpper() + " ";
        }
        
        // Show binary conversion in binary input field
        binaryInput->blockSignals(true);
        binaryInput->setText(binary.trimmed());
        binaryInput->blockSignals(false);
        
        statusLabel->setText(QString("✓ Text to Hex: %1").arg(hex.trimmed()));
        statusLabel->setStyleSheet("color: #27ae60;");
    }
    
    void copyToClipboard(const QString &text) {
        if (!text.isEmpty()) {
            QClipboard *clipboard = QApplication::clipboard();
            clipboard->setText(text);
            statusLabel->setText("✓ Copied to clipboard!");
            statusLabel->setStyleSheet("color: #27ae60;");
        }
    }
    
    void clear() {
        decimalInput->blockSignals(true);
        binaryInput->blockSignals(true);
        hexInput->blockSignals(true);
        asciiInput->blockSignals(true);
        textInput->blockSignals(true);
        
        decimalInput->clear();
        binaryInput->clear();
        hexInput->clear();
        asciiInput->clear();
        textInput->clear();
        statusLabel->clear();
        
        decimalInput->blockSignals(false);
        binaryInput->blockSignals(false);
        hexInput->blockSignals(false);
        asciiInput->blockSignals(false);
        textInput->blockSignals(false);
        
        decimalInput->setFocus();
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    BinaryConverter converter;
    converter.show();
    return app.exec();
}

#include "main.moc"
