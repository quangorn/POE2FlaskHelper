# POE2FlaskHelper — история версий

Формат номера — `1.major.minor` (ведущая цифра — серия, всегда `1`):

- **major** — новая пользовательская фича: `1.1.0 -> 1.2.0` (последняя цифра сбрасывается в 0);
- **minor** — фикс бага или небольшое изменение поведения: `1.1.0 -> 1.1.1`;
- **смена серии** — `1.x.y -> 2.0.0`: только существенная переработка архитектуры;
- **версия не поднимается, если код проекта не менялся** — exe актуален. «Код проекта» =
  `src/` и `res/` ассеты/rc/manifest (всё, что линкуется в exe). Версию не поднимают
  правки `tests/`, документации (`docs/SPEC.md`, `docs/plan.md`, `docs/plan-release.md`,
  `docs/plan-hot-reload.md`, `docs/backlog.md`, `README.md`, `README.ru.md`,
  `res/README.txt.in`, `res/README.ru.txt.in`), `research/`, `scanner/`, `build.sh`,
  `version.sh`, `release.sh`, `config.json`, `offsets.json`, `res/gen_assets.py`.
  Переименование 2026-11-09 (README convention): plain `CHANGELOG.md` — английские
  заметки релизов, русская история — `CHANGELOG.ru.md`.

Единственный источник номера — `project(POE2FlaskHelper VERSION ...)` в `CMakeLists.txt`
(SPEC §2.2): он попадает в `build/version.h` (`--version`, лог старта), VERSIONINFO,
манифест, генерируемый `README.txt` и имя архива. Поднимается только через `./version.sh`:

```
./version.sh major "описание фичи" --en "English release note"
./version.sh minor "описание фикса" --en "English release note"
./version.sh series "описание" --en "English note"   # смена серии: 1.x.y -> 2.0.0
./version.sh check        # гейт согласованности код<->версия, вызывает build.sh
```

`version.sh` правит `CMakeLists.txt`, эту таблицу (записи newest-first) и `CHANGELOG.md`
(английская заметка релиза), коммит и сборка вручную; автокоммита и git-тегов нет. Правила и гейт — SPEC §2.4.

## 1.5.0 — 2026-12-15 — major

несколько порогов с индивидуальными таймаутами на каждый Vital: список thresholds в config.json (каноническая форма записи), общий кулдаун-таймер Vital'а; старый скалярный формат по-прежнему читается как одно правило

## 1.4.1 — 2026-12-11 — minor

rev35 офсеты под патч игры 1.0.0: CLU_Capacity в bucket переехал на +0x30 (второй StdVector после Data вместо UnknownPtr), LocalPlayers AreaInstance+0x5D0, Ward 0x330; сканер poe_scan.py и цепочка приложения читают Capacity по новому необязательному ключу CLU_Capacity offsets.json

## 1.4.0 — 2026-11-23 — major

пункт меню трея «Edit config» открывает config.json в редакторе по ассоциации .json (verb edit), fallback notepad.exe; при неудаче — warn в лог без окна сообщения; меню — три пункта с разделителем перед Exit, WAV на этот пункт не играется; сохранение файла применяется существующим 5 с циклом hot-reload (config.json reloaded (…) + reload.wav); documented-хук PostMessageW(WM_COMMAND, 1003); затронуты SPEC §1/§2.3/§3/§4.2/§4.3/§7/§8/§9, README EN/RU

## 1.3.0 — 2026-11-08 — major

строгая валидация конфига (неизвестный ключ = невалидный: старт — MessageBox и выход 2, runtime — текущий конфиг сохраняется); press/held-строки «% <=»; первая info-строка значений vitals; config.json создаётся при первом запуске (не в архиве); GameVersion в offsets.json и poe2-версия в имени архива; английские и русские README; релизы на GitHub (release.sh, отключение --no-upload)

## 1.2.3 — 2026-11-08 — minor

закрытие minors ревью раунда 1.2.2: win_text.h wording, SPEC-атрибуция §3, факты закрытия 1.2.1, стиль статусов

## 1.2.2 — 2026-11-08 — minor

закрытие minors ревью раунда 1.2.1: SPEC §3 дерево + win_text.h, LEAN_AND_MEAN-защита, перенос комментариев

## 1.2.1 — 2026-11-08 — minor

закрытие minors hot-reload: единый to_wide (win_text.h), тест json_broken на пустой текст, именованная база штампа, комментарии/includes, SPEC-шапка §2.3

## 1.2.0 — 2026-11-08 — major

config.json hot reload + reload.wav

## 1.1.1 — 2026-11-08 — minor

тултип с именем+версией первой строкой; фикс громкости: поиск WAVE-ресурса по строковому типу и языку 0x409, буфер SND_MEMORY живёт до конца проигрывания; build.sh clean-build

## 1.1.0 — 2026-11-08 — major

звук из конфига: sound.volume 0..100 (PCM16-масштабирование при каждом проигрывании, SND_MEMORY) + фикс тултипа трея NIF_SHOWTIP при NOTIFYICON_VERSION_4

## 1.0.0 — 2026-11-08 — первый релиз

MVP по SPEC v1.1, этапы 0–5 плана плюс live-тесты L1/M1 (173 теста, `ctest` зелёный):

- трей с пунктами Enabled/Disabled (галочка) и Exit, глобальный Ctrl+9 с обработкой
  занятой комбинации, `enable.wav` / `disable.wav` (PCM16), пользовательская иконка;
- async-лог с ротацией и local-штампами, `config.json` / `offsets.json` по SPEC §5–§6,
  скан сигнатуры чанками 1 МБ, цепочка адресации A–J, Vital'ы HP / Mana / Energy Shield /
  Ward / Rage, `evaluate()` с порогом, кулдауном от последней отправки и foreground-gate,
  SendInput с scan code и extended-флагами;
- состояние In menu / loading (`Phase::InMenu`) убирает info-спам главного меню,
  held-строка окна кулдауна пишется один раз за окно;
- путь Admin: error-лог + тултип «Admin rights required» с троттлом 5 с и восстановлением;
- сборка: `build.sh` (vcvars64 → VS cmake/ninja → Release → strip + целостность →
  `ctest` → zip), smoke-запуск staged-копии, zip-гейт состава.

Состав архива: `POE2FlaskHelper.exe` + `config.json` + `offsets.json` + `README.txt`.
Коммиты `213bf35` (этап 0) … `c499602` (live-тесты M1).
