#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <filesystem>

struct FontInfo {
    std::string name;
    std::string url;
    std::string desc;
};

int main(int argc, char** argv) {
    // Путь для вывода: из аргумента командной строки или по умолчанию
    std::string outPath = (argc > 1) ? argv[1] : "synergy_info.html";

    // Данные организации
    const std::string fullName =
        "Автономная некоммерческая организация высшего образования "
        "«Московский университет \"Синергия\"»";
    const std::string shortName = "Университет «Синергия»";
    const std::string legalForm = "Автономная некоммерческая организация (АНО)";
    const std::string inn = "7729152149";
    const std::string ogrn = "1037700232558";
    const std::string legalAddr = "129090, г. Москва, ул. Мещанская, д. 9/14, стр. 1";
    const std::string factAddr = "г. Москва, Ленинградский проспект, д. 80";
    const std::vector<std::string> services = {
        "Высшее образование (бакалавриат, магистратура, специалитет)",
        "Среднее профессиональное образование (колледж)",
        "Дополнительное профессиональное образование",
        "Бизнес-образование и курсы повышения квалификации",
        "Научно-исследовательская деятельность"
    };

    // Официальный шрифт + 5 альтернативных
    const std::vector<FontInfo> fonts = {
        {"Montserrat", "https://fonts.googleapis.com/css2?family=Montserrat:wght@400;600;700&display=swap", "Официальный шрифт компании"},
        {"Open Sans",  "https://fonts.googleapis.com/css2?family=Open+Sans:wght@400;600;700&display=swap",  "Нейтральный и читаемый"},
        {"Roboto",     "https://fonts.googleapis.com/css2?family=Roboto:wght@400;500;700&display=swap",     "Современный и технологичный"},
        {"PT Sans",    "https://fonts.googleapis.com/css2?family=PT+Sans:wght@400;700&display=swap",        "Российский шрифт с хорошей кириллицей"},
        {"Raleway",    "https://fonts.googleapis.com/css2?family=Raleway:wght@400;600;700&display=swap",    "Элегантный и утончённый"},
        {"Nunito",     "https://fonts.googleapis.com/css2?family=Nunito:wght@400;600;700&display=swap",     "Дружелюбный и мягкий"}
    };
    const std::string sample =
        "Университет «Синергия» — один из крупнейших частных вузов России, "
        "предлагающий более 200 образовательных программ на 20+ факультетах.";

    // Собираем HTML
    std::ostringstream html;

    html << R"HTML(<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <title>)HTML";
    html << shortName << R"HTML( — информация об организации</title>
)HTML";
    for (const auto& f : fonts)
        html << "    <link href=\"" << f.url << "\" rel=\"stylesheet\">\n";

    html << R"HTML(    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Montserrat', sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            padding: 30px 15px; color: #333;
        }
        .container {
            max-width: 900px; margin: 0 auto; background: #fff;
            padding: 40px; border-radius: 12px;
            box-shadow: 0 10px 30px rgba(0,0,0,0.25);
        }
        h1 { color: #667eea; font-size: 26px; text-align: center;
             border-bottom: 3px solid #667eea; padding-bottom: 15px; margin-bottom: 25px; }
        h2 { color: #764ba2; font-size: 20px; margin: 25px 0 12px; }
        .info { background: #f8f9fa; padding: 15px 20px;
                border-left: 4px solid #667eea; border-radius: 5px; margin: 10px 0; }
        .info b { color: #667eea; }
        ul { margin-left: 30px; margin-top: 10px; }
        li { margin: 6px 0; }
        .font-sample { background: #fffbea; border: 1px solid #f0d97a;
                       border-radius: 8px; padding: 18px 22px; margin: 15px 0; }
        .font-sample h3 { color: #764ba2; margin-bottom: 4px; }
        .font-sample .desc { font-size: 14px; color: #888; font-style: italic; }
        .font-sample .sample { margin-top: 8px; font-size: 16px; }
        .footer { text-align: center; margin-top: 30px; color: #888; font-size: 13px; }
    </style>
</head>
<body>
    <div class="container">
        <h1>Наименование организации на базе, которой Вы проходите практическую подготовку</h1>
        <div class="info"><p><b>Полное наименование:</b> )HTML";
    html << fullName << "</p></div>\n";
    html << "        <div class=\"info\"><p><b>Сокращённое наименование:</b> " << shortName << "</p></div>\n";
    html << "        <div class=\"info\"><p><b>Организационно-правовая форма:</b> " << legalForm << "</p></div>\n";
    html << "        <div class=\"info\"><p><b>ИНН:</b> " << inn
         << " &nbsp;&nbsp; <b>ОГРН:</b> " << ogrn << "</p></div>\n";
    html << "        <div class=\"info\"><p><b>Юридический адрес:</b> " << legalAddr << "</p>\n";
    html << "            <p><b>Фактический адрес:</b> " << factAddr << "</p></div>\n";

    html << R"HTML(        <h2>Основные виды деятельности</h2>
        <div class="info"><ul>
)HTML";
    for (const auto& s : services)
        html << "            <li>" << s << "</li>\n";
    html << "        </ul></div>\n";

    html << R"HTML(        <h2>Варианты шрифтов для оформления страницы</h2>
        <p style="margin-bottom:10px;">Основной текст набран шрифтом <b>Montserrat</b> (официальный). Ниже — 5 альтернативных вариантов для сравнения:</p>
)HTML";
    int i = 1;
    for (const auto& f : fonts) {
        std::string marker = (i == 1) ? " (официальный)" : "";
        html << "        <div class=\"font-sample\" style=\"font-family: '" << f.name << "', sans-serif;\">\n";
        html << "            <h3>" << i << ". " << f.name << marker << "</h3>\n";
        html << "            <p class=\"desc\">" << f.desc << "</p>\n";
        html << "            <p class=\"sample\">" << sample << "</p>\n";
        html << "        </div>\n";
        ++i;
    }

    html << R"HTML(        <p class="footer">Учебный проект · практика в Университете «Синергия»</p>
    </div>
</body>
</html>)HTML";

    // Создаём папку вывода, если её нет, и пишем файл в бинарном режиме (UTF-8 как есть)
    std::filesystem::path p(outPath);
    if (p.has_parent_path())
        std::filesystem::create_directories(p.parent_path());

    std::ofstream out(outPath, std::ios::binary);
    if (!out) {
        std::cerr << "Не удалось записать файл: " << outPath << "\n";
        return 1;
    }
    out << html.str();
    out.close();

    std::cout << "OK: создан " << outPath << "\n";
    return 0;
}