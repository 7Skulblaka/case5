#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Генератор HTML-страницы с информацией об организации
(Университет Синергия) и кнопками смены шрифтов.
Отчет сделал: Милишенко Юрий Юрьевич
"""

import os

# Информация об организации
ORG_NAME = "Университет «Синергия»"
ORG_DESCRIPTION = (
    "Университет «Синергия» — крупнейший частный вуз России, "
    "основанный в 1995 году. Образовательная платформа, объединяющая "
    "школу, колледж, университет, бизнес-образование и курсы. "
    "Более 40 факультетов, 1000+ образовательных программ, "
    "200 000+ учащихся и 500 000+ выпускников. "
    "Филиалы университета расположены в 7 странах мира."
)
ORG_ADDRESS = "г. Москва, Ленинградский пр-т, д. 80, корпуса Г, Ж"
ORG_PHONE = "8 800 100-00-11"
ORG_SITE = "https://synergy.ru"
OFFICIAL_FONT = "synergy-sans, Arial, sans-serif"

# 5 альтернативных шрифтов
ALTERNATIVE_FONTS = [
    ("Roboto", "Roboto, sans-serif"),
    ("Open Sans", "Open Sans, sans-serif"),
    ("Montserrat", "Montserrat, sans-serif"),
    ("PT Sans", "PT Sans, sans-serif"),
    ("Inter", "Inter, sans-serif"),
]

# Собираем список кнопок смены шрифтов
font_buttons_html = ""
for name, family in ALTERNATIVE_FONTS:
    font_buttons_html += (
        f'        <button class="font-btn" data-font="{family}">{name}</button>\n'
    )

# HTML-шаблон
HTML_TEMPLATE = f'''<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Информация об организации</title>
    <link rel="preconnect" href="https://fonts.googleapis.com">
    <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
    <link href="https://fonts.googleapis.com/css2?family=Roboto&family=Open+Sans&family=Montserrat&family=PT+Sans&family=Inter&display=swap" rel="stylesheet">
    <style>
        * {{
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }}

        body {{
            font-family: {OFFICIAL_FONT};
            background: #f5f5f7;
            color: #1c1c1c;
            line-height: 1.6;
            padding: 40px 20px;
        }}

        .container {{
            max-width: 960px;
            margin: 0 auto;
            background: #ffffff;
            border-radius: 16px;
            box-shadow: 0 4px 24px rgba(0, 0, 0, 0.06);
            overflow: hidden;
        }}

        .header {{
            background: #ed131c;
            color: #ffffff;
            padding: 32px 40px;
        }}

        .header h1 {{
            font-size: 28px;
            font-weight: 700;
            margin-bottom: 8px;
        }}

        .header .subtitle {{
            font-size: 14px;
            opacity: 0.9;
        }}

        .content {{
            padding: 40px;
        }}

        .section {{
            margin-bottom: 28px;
        }}

        .section h2 {{
            font-size: 20px;
            font-weight: 700;
            color: #ed131c;
            margin-bottom: 12px;
            border-bottom: 2px solid #ed131c;
            padding-bottom: 6px;
        }}

        .section p,
        .section li {{
            font-size: 16px;
            color: #333;
        }}

        .section ul {{
            list-style: none;
            padding-left: 0;
        }}

        .section ul li {{
            padding: 6px 0;
            padding-left: 20px;
            position: relative;
        }}

        .section ul li::before {{
            content: "▸";
            position: absolute;
            left: 0;
            color: #ed131c;
            font-weight: bold;
        }}

        .info-grid {{
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(240px, 1fr));
            gap: 16px;
            margin-top: 12px;
        }}

        .info-card {{
            background: #fafafa;
            border-left: 4px solid #ed131c;
            padding: 14px 18px;
            border-radius: 8px;
        }}

        .info-card .label {{
            font-size: 12px;
            color: #888;
            text-transform: uppercase;
            letter-spacing: 0.5px;
            margin-bottom: 4px;
        }}

        .info-card .value {{
            font-size: 15px;
            color: #1c1c1c;
            font-weight: 500;
        }}

        .info-card .value a {{
            color: #ed131c;
            text-decoration: none;
        }}

        .info-card .value a:hover {{
            text-decoration: underline;
        }}

        /* Панель смены шрифтов */
        .font-panel {{
            background: #fafafa;
            padding: 20px 40px;
            border-top: 1px solid #eee;
            border-bottom: 1px solid #eee;
        }}

        .font-panel h3 {{
            font-size: 14px;
            color: #666;
            margin-bottom: 12px;
            text-transform: uppercase;
            letter-spacing: 0.5px;
        }}

        .font-buttons {{
            display: flex;
            flex-wrap: wrap;
            gap: 10px;
        }}

        .font-btn {{
            font-family: inherit;
            padding: 10px 18px;
            background: #ffffff;
            color: #1c1c1c;
            border: 2px solid #ddd;
            border-radius: 8px;
            cursor: pointer;
            font-size: 14px;
            font-weight: 500;
            transition: all 0.2s ease;
        }}

        .font-btn:hover {{
            border-color: #ed131c;
            color: #ed131c;
            transform: translateY(-1px);
        }}

        .font-btn.active {{
            background: #ed131c;
            color: #ffffff;
            border-color: #ed131c;
        }}

        /* Подвал */
        .footer {{
            background: #1c1c1c;
            color: #ffffff;
            padding: 24px 40px;
            text-align: center;
            font-size: 14px;
        }}

        .footer .author {{
            font-weight: 600;
            color: #ed131c;
            font-size: 15px;
            margin-bottom: 6px;
        }}

        .footer .note {{
            opacity: 0.7;
            font-size: 13px;
        }}

        @media (max-width: 640px) {{
            .header, .content, .font-panel, .footer {{
                padding: 24px 20px;
            }}
            .header h1 {{
                font-size: 22px;
            }}
        }}
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>Университет Синергия</h1>
            <div class="subtitle">Отчёт по практической подготовке</div>
        </div>

        <div class="content">
            <div class="section">
                <h2>Об организации</h2>
                <p>{ORG_DESCRIPTION}</p>
            </div>

            <div class="section">
                <h2>Контактная информация</h2>
                <div class="info-grid">
                    <div class="info-card">
                        <div class="label">Наименование</div>
                        <div class="value">{ORG_NAME}</div>
                    </div>
                    <div class="info-card">
                        <div class="label">Адрес</div>
                        <div class="value">{ORG_ADDRESS}</div>
                    </div>
                    <div class="info-card">
                        <div class="label">Телефон</div>
                        <div class="value">{ORG_PHONE}</div>
                    </div>
                    <div class="info-card">
                        <div class="label">Сайт</div>
                        <div class="value"><a href="{ORG_SITE}" target="_blank">{ORG_SITE}</a></div>
                    </div>
                </div>
            </div>

            <div class="section">
                <h2>Основные сведения</h2>
                <ul>
                    <li>Год основания: <strong>1995</strong></li>
                    <li>Количество факультетов: <strong>более 40</strong></li>
                    <li>Образовательных программ: <strong>более 1000</strong></li>
                    <li>Количество учащихся: <strong>более 200 000</strong></li>
                    <li>Количество выпускников: <strong>более 500 000</strong></li>
                    <li>Филиалы в <strong>7 странах мира</strong></li>
                    <li>Государственная лицензия и аккредитация</li>
                </ul>
            </div>
        </div>

        <div class="font-panel">
            <h3>Смена шрифта (5 альтернативных вариантов)</h3>
            <div class="font-buttons">
                <button class="font-btn active" data-font="{OFFICIAL_FONT}">Synergy Sans (официальный)</button>
{font_buttons_html.rstrip()}
            </div>
        </div>

        <div class="footer">
            <div class="author">Отчет сделал: Милишенко Юрий Юрьевич</div>
            <div class="note">© 2026. Все права защищены.</div>
        </div>
    </div>

    <script>
        // Логика смены шрифтов
        const fontButtons = document.querySelectorAll('.font-btn');
        fontButtons.forEach(btn => {{
            btn.addEventListener('click', () => {{
                const font = btn.getAttribute('data-font');
                document.body.style.fontFamily = font;
                fontButtons.forEach(b => b.classList.remove('active'));
                btn.classList.add('active');
            }});
        }});
    </script>
</body>
</html>
'''


def generate_html(output_filename="report.html"):
    """Генерирует HTML-файл с информацией об организации."""
    with open(output_filename, "w", encoding="utf-8") as f:
        f.write(HTML_TEMPLATE)
    print(f"✓ HTML-страница успешно сгенерирована: {os.path.abspath(output_filename)}")


if __name__ == "__main__":
    generate_html("synergy_report.html")