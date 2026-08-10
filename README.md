# Scrapper

A Windows desktop web-scraping tool (C++20 / Qt6) with four scraping modes and a headless CLI for long batch runs. Reads input lists from **CSV or XLSX**, writes results to **CSV** as it goes, and supports resumable crawls via checkpoint files.

**Version:** 2.0

---

## Scraping modes

| Mode | Input | What it does | Output columns |
|------|-------|--------------|----------------|
| **Clutch** | CSV/XLSX with company name + Clutch profile URL columns | Fetches each Clutch.co profile (via FlareSolverr or ScraperAPI to bypass Cloudflare), extracts the company's website URL, then visits the website and harvests email addresses | Name, Clutch URL, Website URL, Emails, Error |
| **Universal (General)** | CSV/XLSX with a URL column | Fetches each URL directly and extracts page title, meta description, emails, final URL and HTTP status | Input URL, Final URL, Page Title, Emails, HTTP Status, Error |
| **Email** | CSV/XLSX with a URL column | Like Universal but focused on email harvesting — also tries the site's `/contact` page when the homepage has no emails | Website URL, Emails, Error |
| **TopDoctors** | Optional — none for a full crawl, or a CSV/XLSX of profile URLs | Crawls TopDoctors country directories (doctor profiles) into a 40-column CSV. See below. | 40 columns (identity, specialty, registration no., clinics, CV sections, reviews, …) |

## TopDoctors mode

Scrapes doctor profiles from **8 TopDoctors country sites**, which all share one Cloudflare-protected Nuxt SSR platform:

| Code | Site | Notes |
|------|------|-------|
| `uk` | topdoctors.co.uk | |
| `es` | topdoctors.es | |
| `it` | topdoctors.it | path segment is `/dottor/`, not `/doctor/` |
| `mx` | topdoctors.mx | largest site (~13k doctors) |
| `co` | topdoctors.com.co | |
| `cl` | topdoctors.cl | |
| `ar` | topdoctors.com.ar | |
| `ie` | topdoctors.ie | |

- **Two-phase, resumable crawl:** phase 1 discovers profile URLs from listing pages (`/<segment>/?page=1..N`), phase 2 fetches and parses each profile. Discovery and scraping are interleaved so rows land in the CSV within seconds. Checkpoint files (`<out>.done`, `<out>.<code>.urls.tsv`) next to the output CSV make interrupted runs resumable.
- **Extraction:** most fields come from the single JSON-LD `@graph` block on every profile page (parsed with nlohmann-json); biography, CV sections and LinkedIn are scraped from the rendered HTML. National registration numbers (GMC / colegiado / albo / cédula) all land in the `gmc_registration` column.
- **No country selection needed:** a full crawl (no input file) runs **all 8 sites sequentially into one CSV** (`country` / `source_site` columns identify each row); input-list mode auto-detects each URL's site, so mixed-country lists are fine.
- **Known-blank columns (site limitations):** `email` (site publishes no doctor emails), `personal_website`; `telephone` is TopDoctors' booking line, not the doctor's; `linkedin_url` is usually blank; `cv_positions` is typically blank outside the UK.

### FlareSolverr is a hard requirement

Clutch and TopDoctors modes fetch through [FlareSolverr](https://github.com/FlareSolverr/FlareSolverr) to solve Cloudflare's challenge — plain requests get 403.

```
docker run -d -p 8191:8191 ghcr.io/flaresolverr/flaresolverr:latest
```

Then use `http://localhost:8191` as the FlareSolverr URL.

> **Concurrency must stay at 1 for TopDoctors.** FlareSolverr solves one Cloudflare challenge at a time on a single browser; more workers make requests time out. The GUI forces Threads=1 when TopDoctors is selected. Once the first challenge is solved, subsequent requests are fast (~5–8 s).

---

## GUI usage

Run `scrapper.exe` (no arguments) to open the GUI:

1. Pick a **mode** (Clutch / Universal / Email / TopDoctors).
2. **Browse** for the input file (CSV or XLSX) — column dropdowns populate from its headers. For TopDoctors, leaving the input empty means "full crawl of all 8 sites".
3. Choose the output CSV path (a default is suggested next to the input).
4. Set threads / delay / proxy as needed; for Clutch and TopDoctors, fill in the FlareSolverr URL (and optionally a ScraperAPI key for Clutch).
5. **Start**. Results stream into the table and the CSV simultaneously; **Stop** finishes in-flight items and exits cleanly.

## Headless CLI (TopDoctors)

For long overnight runs, use the CLI branches (progress goes to `<out.csv>.log`, a chunk-wise feed with a marker every 25 records by default):

```powershell
# Full crawl of ALL 8 country sites into one CSV
scrapper.exe --td-crawl http://localhost:8191 out.csv [max_pages] [max_profiles] [chunk_size]

# Single-site crawl — insert a site code (uk|es|it|mx|co|cl|ar|ie) or host URL
scrapper.exe --td-crawl mx http://localhost:8191 mexico.csv
# (--td-crawl-es is kept as an alias of `--td-crawl es`)

# Scrape exactly the profile URLs found in an input file (any column, CSV or XLSX)
scrapper.exe --td-list http://localhost:8191 input.xlsx out.csv [chunk_size]

# Offline parser self-test against saved HTML (no network)
scrapper.exe --td-selftest profile.html listing.html out.txt [host]
```

Notes:

- `[max_pages]` / `[max_profiles]` caps apply **per site** in all-sites mode; `0` (or omitted) means no cap.
- This is a WIN32 GUI executable — from PowerShell use `Start-Process -Wait` for headless runs so the shell waits for completion.
- Don't write output into `build\Release\` (it's the build directory).

## Scale expectations (TopDoctors, at concurrency 1)

Listing pages ≈ ×10 doctors: uk 561, es 1098, it 533, mx 1308, co 588, cl 171, ar 137, ie 56 pages. The UK alone is ~6,200 FlareSolverr fetches (~overnight); Mexico and Spain are roughly a full day each.

---

## Building

**Prerequisites:** Visual Studio 2022 (MSVC x64), CMake ≥ 3.25, [vcpkg](https://github.com/microsoft/vcpkg) at `C:\vcpkg`, and Qt6 (from vcpkg or the official Qt installer).

Dependencies (via the vcpkg manifest [vcpkg.json](vcpkg.json)): **curl** (ssl + brotli), **nlohmann-json**, plus **Qt6** Core/Gui/Widgets and **zlib**.

Two CMake presets are provided in [CMakePresets.json](CMakePresets.json):

```powershell
# CMake is typically not on PATH — use the VS-bundled one:
$cmake = "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"

# Configure (re-run after changing vcpkg.json)
& $cmake -S d:\scrapper -B d:\scrapper\build

# Build
& $cmake --build d:\scrapper\build --config Release
```

The runnable binary is **`build\Release\scrapper.exe`** — it has the Qt DLLs and `platforms\` plugin folder deployed beside it. (A bare copy of `scrapper.exe` elsewhere will not launch without those DLLs.)

### Installer

An Inno Setup installer lives in [installer/](installer/) (`scrapper_setup.iss`, built by `build_installer.ps1`); the output is `installer\output\Scrapper_Setup_v2.0.exe`. Rebuild it after code changes if distributing.

---

## Project structure

```
src/
  main.cpp               Entry point: CLI branches (--td-*) then Qt GUI
  main_window.h/.cpp     Qt6 main window (mode selection, files, settings, results table)
  scraper_thread.h/.cpp  QThread that runs the selected mode off the GUI thread
  clutch_scraper.h/.cpp  Clutch mode: worker pool, FlareSolverr/ScraperAPI fetch, email harvest
  general_scraper.h/.cpp Universal + Email modes: direct fetch, title/meta/email extraction
  topdoctors_scraper.h/.cpp  TopDoctors mode: sites table, JSON-LD + HTML parsers,
                             resumable two-phase crawl (Qt-free, also used headless)
  csv_reader.h/.cpp      Streaming CSV reader
  xlsx_reader.h/.cpp     Single-sheet XLSX reader (zlib only) + unified FileReader
  output_writer.h/.cpp   Thread-safe CSV writer (append mode for resume)
installer/               Inno Setup script + installer build assets
tools/                   Helper scripts
CMakeLists.txt           Build definition (Qt6, CURL, ZLIB, nlohmann-json)
CMakePresets.json        release-vcpkg / release-qt-installer presets
vcpkg.json               vcpkg manifest
```

Architecture notes:

- Scraping engines are plain C++ (no Qt) so they run identically under the GUI thread and the headless CLI; `ScraperThread` bridges them to Qt signals/slots.
- Each mode uses a worker pool with a shared queue, per-worker curl handles, configurable delay/retries/backoff, and cooperative stop (in-flight items finish; nothing new is submitted).
- All CSV writes are thread-safe and incremental — output is usable even if a run is interrupted.

## Legal note

Scraped profile data (names, registration numbers, phone, CV, LinkedIn) is personal data under UK GDPR and equivalent regimes, and target sites' terms of service may forbid scraping. Establishing a lawful basis for collection and use is the operator's responsibility.
#   s c r a p p e r  
 