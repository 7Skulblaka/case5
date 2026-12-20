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
    std::string outPath = (argc > 1) ? argv[1] : "synergy_info.html";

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

    const std::vector<FontInfo> fonts = {
        {"Montserrat", "https://fonts.googleapis.com/css2?family=Montserrat:wght@400;600;700&display=swap", "Официальный шрифт компании"},
        {"Open Sans",  "https://fonts.googleapis.com/css2?family=Open+Sans:wght@400;600;700&display=swap",  "Нейтральный и читаемый"},
        {"Roboto",     "https://fonts.googleapis.com/css2?family=Roboto:wght@400;500;700&display=swap",     "Современный и технологичный"},
        {"PT Sans",    "https://fonts.googleapis.com/css2?family=PT+Sans:wght@400;700&display=swap",        "Российский шрифт с хорошей кириллицей"},
        {"Raleway",    "https://fonts.googleapis.com/css2?family=Raleway:wght@400;600;700&display=swap",    "Элегантный и утончённый"},
        {"Nunito",     "https://fonts.googleapis.com/css2?family=Nunito:wght@400;600;700&display=swap",     "Дружелюбный и мягкий"}
    };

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
            padding: 30px 15px;
            color: #333;
            transition: font-family 0.3s ease;
        }
        .container {
            max-width: 900px;
            margin: 0 auto;
            background: #fff;
            padding: 40px;
            border-radius: 12px;
            box-shadow: 0 10px 30px rgba(0,0,0,0.25);
        }
        h1 {
            color: #667eea;
            font-size: 26px;
            text-align: center;
            border-bottom: 3px solid #667eea;
            padding-bottom: 15px;
            margin-bottom: 25px;
        }
        h2 {
            color: #764ba2;
            font-size: 20px;
            margin: 25px 0 12px;
        }
        .info {
            background: #f8f9fa;
            padding: 15px 20px;
            border-left: 4px solid #667eea;
            border-radius: 5px;
            margin: 10px 0;
        }
        .info b { color: #667eea; }
        ul { margin-left: 30px; margin-top: 10px; }
        li { margin: 6px 0; }

        /* Панель переключения шрифтов */
        .font-switcher {
            position: sticky;
            top: 0;
            background: rgba(255, 255, 255, 0.95);
            backdrop-filter: blur(10px);
            padding: 20px;
            border-radius: 10px;
            margin-bottom: 30px;
            box-shadow: 0 4px 15px rgba(0,0,0,0.1);
            z-index: 100;
        }
        .font-switcher h3 {
            color: #667eea;
            margin-bottom: 15px;
            font-size: 16px;
        }
        .font-buttons {
            display: flex;
            flex-wrap: wrap;
            gap: 10px;
        }
        .font-btn {
            padding: 10px 20px;
            border: 2px solid #667eea;
            background: #fff;
            color: #667eea;
            border-radius: 6px;
            cursor: pointer;
            font-size: 14px;
            font-weight: 600;
            transition: all 0.2s ease;
        }
        .font-btn:hover {
            background: #667eea;
            color: #fff;
            transform: translateY(-2px);
            box-shadow: 0 4px 10px rgba(102, 126, 234, 0.3);
        }
        .font-btn.active {
            background: #667eea;
            color: #fff;
            box-shadow: 0 4px 10px rgba(102, 126, 234, 0.4);
        }
        .current-font {
            margin-top: 15px;
            padding: 10px;
            background: #fffbea;
            border: 1px solid #f0d97a;
            border-radius: 5px;
            font-size: 14px;
        }
        .current-font b { color: #764ba2; }

        .footer {
            text-align: center;
            margin-top: 30px;
            color: #888;
            font-size: 13px;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>Наименование организации на базе, которой Вы проходите практическую подготовку</h1>

        <div class="font-switcher">
            <h3>🎨 Выберите шрифт для отображения страницы:</h3>
            <div class="font-buttons">
)HTML";

    // Генерируем кнопки для каждого шрифта
    for (size_t i = 0; i < fonts.size(); ++i) {
        std::string activeClass = (i == 0) ? " active" : "";
        html << "                <button class=\"font-btn" << activeClass 
             << "\" onclick=\"changeFont('" << fonts[i].name << "', this)\" style=\"font-family: '" 
             << fonts[i].name << "', sans-serif;\">" << fonts[i].name << "</button>\n";
    }

    html << R"HTML(            </div>
            <div class="current-font">
                <b>Текущий шрифт:</b> <span id="currentFontName">Montserrat</span> — <span id="currentFontDesc">Официальный шрифт компании</span>
            </div>
        </div>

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

    html << R"HTML(        <p class="footer">Учебный проект · практика в Университете «Синергия»</p>
    </div>

    <script>
        const fontDescriptions = {
)HTML";

    // JavaScript объект с описаниями шрифтов
    for (size_t i = 0; i < fonts.size(); ++i) {
        html << "            \"" << fonts[i].name << "\": \"" << fonts[i].desc << "\"";
        if (i < fonts.size() - 1) html << ",";
        html << "\n";
    }

    html << R"HTML(        };

        function changeFont(fontName, btn) {
            // Меняем шрифт всего документа
            document.body.style.fontFamily = "'" + fontName + "', sans-serif";
            
            // Обновляем информацию о текущем шрифте
            document.getElementById('currentFontName').textContent = fontName;
            document.getElementById('currentFontDesc').textContent = fontDescriptions[fontName];
            
            // Убираем активный класс у всех кнопок
            document.querySelectorAll('.font-btn').forEach(b => b.classList.remove('active'));
            
            // Добавляем активный класс нажатой кнопке
            btn.classList.add('active');
        }
    </script>
</body>
</html>)HTML";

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
