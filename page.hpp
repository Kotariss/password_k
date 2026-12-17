#pragma once

// Страница встроена в программу.
inline constexpr const char* PAGE = R"HTML(<!doctype html>
<html lang="ru">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Проверка пароля</title>

<style>
:root {
    font-family: system-ui, -apple-system, "Segoe UI", sans-serif;
    color: #1c2934;
    background: #f3f5f4;
    --green: #257858;
    --line: #dce3df;
}

* {
    box-sizing: border-box;
}

body {
    margin: 0;
}

main {
    max-width: 980px;
    margin: 45px auto 70px;
    padding: 0 30px;
}

.eyebrow {
    font-size: 11px;
    letter-spacing: 2px;
    color: var(--green);
    font-weight: 700;
}

h1 {
    font-size: clamp(30px, 5vw, 44px);
    letter-spacing: -1.5px;
    margin: 14px 0 28px;
}

p {
    color: #66736e;
    line-height: 1.6;
}

.grid {
    display: grid;
    grid-template-columns: 1.45fr 1fr;
    gap: 22px;
    align-items: start;
}

.card {
    background: white;
    border: 1px solid var(--line);
    border-radius: 18px;
    padding: 28px;
}

.side {
    background: #eaf0ec;
}

h2 {
    font-size: 18px;
    margin: 0 0 20px;
}

label {
    font-size: 13px;
    font-weight: 600;
    display: block;
    margin-bottom: 9px;
}

.field {
    display: flex;
    border: 1px solid #c7d3cc;
    border-radius: 10px;
    background: white;
    overflow: hidden;
}

.field:focus-within {
    outline: 2px solid #9cc7b2;
    outline-offset: 2px;
}

input {
    width: 100%;
    min-width: 0;
    border: 0;
    outline: none;
    font-size: 17px;
    padding: 15px;
    background: transparent;
    color: #1c2934;
}

button {
    font: inherit;
    cursor: pointer;
    border: 0;
    border-radius: 9px;
}

#toggle {
    font-size: 12px;
    padding: 0 12px;
    background: white;
    color: #40644f;
}

button:focus-visible {
    outline: 3px solid #7fae99;
    outline-offset: 3px;
}

.hint {
    font-size: 11px;
    line-height: 1.6;
    color: #79857e;
    margin: 10px 0 20px;
}

.actions {
    display: flex;
    gap: 10px;
}

.primary {
    background: var(--green);
    color: white;
    padding: 12px 20px;
    font-size: 13px;
    font-weight: 600;
}

.primary:hover {
    background: #1b6045;
}

.primary:disabled {
    opacity: .6;
}

.secondary {
    background: #f0f3f1;
    color: #516359;
    padding: 12px 16px;
    font-size: 13px;
}

.result {
    margin-top: 28px;
    padding-top: 22px;
    border-top: 1px solid var(--line);
}

.result-head {
    display: flex;
    justify-content: space-between;
    gap: 10px;
    align-items: center;
}

#level {
    font-size: 15px;
    font-weight: 650;
}

#score {
    white-space: nowrap;
    color: #6d7e73;
    font-size: 12px;
}

.track {
    height: 7px;
    border-radius: 10px;
    background: #edf0ee;
    overflow: hidden;
    margin: 15px 0 20px;
}

#fill {
    height: 100%;
    width: 0;
    background: var(--green);
    transition: width .3s;
}

#checks {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 10px;
    font-size: 12px;
    color: #78857d;
}

.check.ok {
    color: #257858;
}

ul {
    padding-left: 18px;
    line-height: 1.7;
    color: #61736a;
    font-size: 13px;
}

li {
    padding: 4px 0;
}

.step {
    display: flex;
    gap: 12px;
    margin: 20px 0;
}

.number {
    font-size: 11px;
    border: 1px solid #c7d9ce;
    border-radius: 50%;
    width: 25px;
    height: 25px;
    flex-shrink: 0;
    display: grid;
    place-items: center;
    color: var(--green);
}

.step strong {
    font-size: 13px;
}

.step p {
    margin: 3px 0;
    font-size: 12px;
}

.error {
    color: #b33e42 !important;
}

@media (max-width: 720px) {
    main {
        margin-top: 20px;
        padding: 0 18px;
    }

    .grid {
        grid-template-columns: 1fr;
    }

    .card {
        padding: 22px;
    }

    h1 {
        letter-spacing: -1px;
    }
}
</style>
</head>

<body>
<main>
    <div class="eyebrow">Безопасность</div>
    <h1>Насколько надёжен пароль?</h1>

    <div class="grid">
        <section class="card" aria-label="Проверка пароля">
            <form id="form" autocomplete="off">
                <label for="password">Ваш пароль</label>

                <div class="field">
                    <input
                        id="password"
                        type="password"
                        maxlength="128"
                        placeholder="Введите пароль"
                        autocomplete="off"
                        spellcheck="false"
                        autocapitalize="off"
                    >

                    <button
                        id="toggle"
                        type="button"
                        aria-pressed="false"
                    >Показать</button>
                </div>

                <div class="hint">
                    Латинские буквы, цифры и знаки без пробелов.
                    До 128 символов.
                </div>

                <div class="actions">
                    <button id="submit" class="primary" type="submit">
                        Проверить пароль →
                    </button>

                    <button id="generate" class="secondary" type="button">
                        Создать пароль
                    </button>

                    <button id="clear" class="secondary" type="button">
                        Очистить
                    </button>
                </div>
            </form>

            <div class="result" aria-live="polite" aria-atomic="true">
                <div class="result-head">
                    <span id="level">Ожидаем ваш пароль</span>
                    <span id="score">— / 100</span>
                </div>

                <div class="track">
                    <div id="fill"></div>
                </div>

                <div id="checks"></div>

                <ul id="tips">
                    <li>Введите пароль и нажмите «Проверить».</li>
                </ul>
            </div>
        </section>

        <aside class="card side">
            <h2>Из чего состоит проверка:</h2>

            <div class="step">
                <span class="number">1</span>
                <div>
                    <strong>Длина</strong>
                    <p>Пароли от 12–16 символов.</p>
                </div>
            </div>

            <div class="step">
                <span class="number">2</span>
                <div>
                    <strong>Разнообразие символов</strong>
                    <p>
                        Строчные и заглавные буквы,
                        цифры и специальные знаки.
                    </p>
                </div>
            </div>

            <div class="step">
                <span class="number">3</span>
                <div>
                    <strong>Предсказуемые сочетания</strong>
                    <p>
                        Повторы, последовательности
                        и частые слова вроде password.
                    </p>
                </div>
            </div>
        </aside>
    </div>
</main>

<script>
const $ = id => document.getElementById(id);
const input = $('password');
let revision = 0;

function reset() {
    $('level').textContent = 'Ожидаем ваш пароль';
    $('level').classList.remove('error');
    $('score').textContent = '— / 100';
    $('fill').style.width = '0%';
    $('checks').replaceChildren();

    const item = document.createElement('li');
    item.textContent = 'Введите пароль и нажмите «Проверить».';
    $('tips').replaceChildren(item);
}

function error(message) {
    reset();
    $('level').textContent = message;
    $('level').classList.add('error');
    $('tips').replaceChildren();
}

$('toggle').onclick = () => {
    const visible = input.type === 'password';

    input.type = visible ? 'text' : 'password';
    $('toggle').textContent = visible ? 'Скрыть' : 'Показать';
    $('toggle').setAttribute('aria-pressed', String(visible));
};

input.oninput = () => {
    revision++;
    reset();
};

$('clear').onclick = () => {
    revision++;
    input.value = '';
    input.type = 'password';

    $('toggle').textContent = 'Показать';
    $('toggle').setAttribute('aria-pressed', 'false');

    reset();
    input.focus();
};

$('generate').onclick = async () => {
    const version = ++revision;
    $('generate').disabled = true;
    try {
        const response = await fetch('/generate', {
            method: 'POST',
            headers: { 'Content-Type': 'text/plain', 'X-Password-Checker': '1' },
            body: '', cache: 'no-store', signal: AbortSignal.timeout(5000)
        });
        if (!response.ok) throw new Error('server');
        const result = await response.json();
        if (version !== revision) return;
        input.value = result.password;
        input.type = 'text';
        $('toggle').textContent = 'Скрыть';
        $('toggle').setAttribute('aria-pressed', 'true');
        $('form').requestSubmit();
    } catch (e) {
        if (version === revision) error('Не удалось создать пароль. Проверьте, что сервер запущен.');
    } finally {
        $('generate').disabled = false;
    }
};

$('form').onsubmit = async event => {
    event.preventDefault();

    const password = input.value;
    const version = ++revision;

    if (!password) {
        reset();
        input.focus();
        return;
    }

    if (!/^[\x21-\x7e]{1,128}$/.test(password)) {
        error('Используйте латиницу, цифры и знаки без пробелов.');
        return;
    }

    $('submit').disabled = true;

    try {
        const response = await fetch('/check', {
            method: 'POST',
            headers: {
                'Content-Type': 'text/plain',
                'X-Password-Checker': '1'
            },
            body: password,
            cache: 'no-store',
            signal: AbortSignal.timeout(5000)
        });

        if (!response.ok) {
            throw new Error('server');
        }

        const result = await response.json();

        if (version !== revision) {
            return;
        }

        $('level').classList.remove('error');
        $('level').textContent = result.level;
        $('score').textContent = result.score + ' / 100';
        $('fill').style.width = result.score + '%';

        $('fill').style.background =
            result.score < 40 ? '#cc6669' :
            result.score < 70 ? '#c39735' : '#257858';

        $('checks').replaceChildren();

        const names = [
            'Строчные буквы',
            'Заглавные буквы',
            'Цифры',
            'Спецсимволы'
        ];

        names.forEach((name, i) => {
            const element = document.createElement('div');

            element.className =
                'check' + (result.types[i] ? ' ok' : '');

            element.textContent =
                (result.types[i] ? '✓ ' : '○ ') + name;

            $('checks').append(element);
        });

        $('tips').replaceChildren();

        result.tips.forEach(tip => {
            const item = document.createElement('li');
            item.textContent = tip;
            $('tips').append(item);
        });
    } catch (e) {
        if (version === revision) {
            error(
                'Нет связи с программой. Проверьте, что сервер запущен.'
            );
        }
    } finally {
        $('submit').disabled = false;
    }
};
</script>
</body>
</html>)HTML";