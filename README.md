<p align="center"><img src="screenshots/logo.png" alt="Aider 2026 logo" width="96"></p>
<h1 align="center">Aider 2026</h1>
<p align="center">AI pair programming in the terminal: edits your repo, commits every change with git, and keeps a map of the whole codebase</p>
<p align="center"><b>Aider 2026 0.86.0 — free download for Windows 10/11 (full version, offline installer, x64) · Updated December 2026</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-GPL--3.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-0.86.0-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_aider-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Aider is an AI pair programming tool that runs in the terminal. You start it in a git repository, add the files you want to work on, and talk to a model in plain text; aider writes the edits straight into your source files. It is distributed as the aider-chat Python package, the source lives at github.com/Aider-AI/aider under an open source license, and version 0.86.0 is the current release. On Windows it installs with a single PowerShell command that pulls Python 3.12 through uv if the machine does not have a suitable interpreter.

A session is a chat where context is explicit. Files enter the chat only when you add them, either on the command line (aider src/app.py) or with /add, and /drop takes them out again. Everything else in the repo reaches the model as a compact repository map rather than full file contents. The map is generated with tree-sitter: it lists files, classes, functions, methods and their signatures, ranks them against the current request and fits the result into a token budget you can raise or lower with --map-tokens. /map prints it, /map-refresh rebuilds it.

Four chat modes cover different jobs. Code mode (the default) edits files. Ask mode answers questions about the code and touches nothing. Architect mode splits the work between two models: a stronger model proposes the change, an editor model turns the proposal into concrete edits. Help mode answers questions about aider itself. You can send one message in another mode with /ask or /architect, or make the switch sticky with /chat-mode.

Git is woven into the workflow. Aider asks to create a repository when you start in a plain folder, commits each accepted edit with a written commit message, and commits your own dirty changes first so the two never mix. /undo discards the last aider commit, /diff shows what changed since your last message, /commit commits dirty edits, /git runs any git command. Aider also lints and tests on its own: /lint fixes style warnings, /run executes a shell command and offers to add the output to the chat, and /test does the same but only inserts the output when the command exits non-zero. --watch-files makes aider watch the repo for one-line comments that begin or end with AI, AI! or AI?, so you can leave instructions from your editor and let aider pick them up.

## Screenshots

![Aider terminal session changing hello to goodbye in hello.py, showing a search-replace diff and the git commit made by aider](screenshots/aider-2026-1.jpg)

![Aider running a shell command it proposed, creating snake_game.py and asking before running pip install pygame](screenshots/aider-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_aider-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features


- **Chat with explicit context:** Files reach the model only when you add them: aider src/main.py at launch, /add src/**/*.py inside the chat, or /ls to see what is in and what is out. /drop removes files to free tokens and /read-only marks a file as reference material that must not be edited.
- **Slash commands:** Around fifty built-in commands cover the whole session: /add, /drop, /ls, /diff, /undo, /commit, /git, /run, /test, /lint, /map, /model, /models, /tokens, /context, /web, /paste, /voice, /clear, /reset, /save, /load, /ask, /code, /architect, /chat-mode, /settings and /help. Tab completion lists them as you type.
- **Repository map:** A tree-sitter map of the whole git repository is attached to every request. It carries the important classes, functions and signatures, is ranked against the current request and is trimmed to fit --map-tokens, so a large project fits in context without pasting whole files.
- **Edit formats the model can handle:** Aider selects an edit format per model and lets you override it with --edit-format: whole (full file rewrite), diff and diff-fenced (search-replace blocks), udiff (unified diff) and editor-diff or editor-whole for architect mode. Diff formats are cheaper on output tokens than whole file rewrites.
- **Architect mode with two models:** /architect hands the planning to an architect model and the actual file edits to an editor model, so a strong reasoning model can design the change while a faster one writes the diff. Add --auto-accept-architect if you want the editor pass to run without a confirmation prompt.
- **Git autocommit and undo:** Every accepted change becomes a git commit with a descriptive message, and pre-existing dirty files are committed first so your edits and aider's never mix. /diff, /undo and /commit cover the common cases, and --no-auto-commits disables the behaviour for people who want to stage by hand.
- **Lint and test loop:** /lint runs your linter and asks the model to fix what it reports; /run runs a shell command and offers to add the output; /test runs tests and feeds the failure back automatically on a non-zero exit. --auto-lint and --auto-test make that loop run after every edit, with commands set by --lint-cmd and --test-cmd.
- **Watch files from your editor:** With --watch-files, aider watches the repo for single line comments that begin or end with AI, AI!, or AI? and treats them as prompts, so you can ask for a change from your IDE while aider stays open in another window.
- **Images, web pages and voice:** Paste or reference an image with /paste, give aider a URL and it scrapes the page to markdown with /web (or straight from your message), and record spoken instructions with /voice or --voice. Reasoning models expose their effort level through /reasoning-effort and /think-tokens.
- **Configuration that survives:** Options live in .aider.conf.yml, read from your home directory, the repo root and the working directory, in that order. API keys go in .env or the environment, --config pins a single file, and --read CONVENTIONS.md loads a standing rules file that is cached with prompt caching.

## What's new in 0.86.0

- **Chat with explicit context**
- **Slash commands**
- **Repository map**
- **Edit formats the model can handle**

## How to install

1. Open PowerShell and run the official installer: powershell -ExecutionPolicy ByPass -c "irm https://aider.chat/install.ps1 | iex". It installs aider in its own environment and pulls Python 3.12 through uv when needed. Alternatives are uv tool install --force --python python3.12 --with pip aider-chat@latest, pipx install aider-chat or a plain pip install aider-chat inside a virtual environment.
2. Provide a model key. Either set an environment variable in the current session (setx ANTHROPIC_API_KEY sk-... and reopen the terminal) or put ANTHROPIC_API_KEY=sk-... in a .env file in the project. For a local server point aider at it, for example aider --model ollama/llama3.1 or --model lmstudio/deepseek-r1.
3. Move into a git repository and start aider with the files you plan to touch: aider src/app.py src/utils.py. On first run, if the folder is not a repo, aider offers to run git init. Run aider with no file arguments and add files later with /add.
4. Ask in plain language. In code mode the reply is a diff, and the edits are applied and committed. Use /ask to talk through the plan without touching files, then switch with /code or /architect and say go ahead. Use /diff to review, /undo to discard, and /tokens to see the context budget.
5. Run things from inside the chat: /run pytest or /test pytest -q to feed failures back to the model, /lint to fix style warnings, /web https://docs.example.com/api to pull a doc page in as markdown, /paste for a screenshot of an error.
6. Set defaults once in .aider.conf.yml at the repo root: model, architect, read, auto-test, lint-cmd, map-tokens, watch-files. Put standing coding rules in CONVENTIONS.md and load it with --read CONVENTIONS.md so they stay read-only and cacheable.
7. To update, close the session and run the installer again, or pipx upgrade aider-chat / uv tool upgrade aider-chat. Chat history, config and .env files stay where they are.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit | Windows 11 with Windows Terminal |
| Python | 3.10, 3.11, 3.12, 3.13 or 3.14; the one-line installer provisions 3.12 with uv | Let aider-install create its own 3.12 environment |
| Git | Git for Windows recommended; aider creates and commits in a repo | Git 2.40 or newer on PATH |
| Model access | API key for a cloud provider, or a local server such as Ollama or LM Studio | Claude, GPT, Gemini, DeepSeek or a local model via --model |
| Memory (RAM) | 2 GB for aider itself; local models need their own VRAM or RAM | 8 GB or more when running local models |
| Disk Space | Around 500 MB for the Python environment and dependencies | SSD with 1 GB free |
| Terminal | PowerShell or Windows Terminal; ANSI colours and keybindings work best there | Windows Terminal with a true color profile |

## Compatibility

- Windows 10 and Windows 11 x64 with PowerShell, plus macOS and Linux from the same package
- Python 3.10 through 3.14; the one-line installer sets up its own Python 3.12 environment
- Cloud models from Anthropic, OpenAI, Google Gemini, DeepSeek, xAI, Groq, Cohere, OpenRouter, Azure, Vertex and Amazon Bedrock
- Local and OpenAI-compatible endpoints: Ollama, LM Studio, llama.cpp servers and any /v1/chat/completions endpoint
- GitHub Copilot accounts can be used as a model provider through --model copilot/...
- Over 100 languages in the repository map, with extra languages added through the tree-sitter-language-pack package
- Chat modes: code, ask, architect, help, plus context mode for inspecting surrounding lines
- Optional browser interface (pip install aider-chat[browser] and aider --browser), playwright extra for JS-heavy pages
- Images (png, jpg, gif) and URLs through /paste and /web, depending on the model's vision and context limits

## FAQ

<details>
<summary>Is Aider free?</summary>

Aider itself is open source with the code public on GitHub and has no paid tier or account. You pay only for the model: an API key billed per token, a subscription you already have, or a local model that runs on your own hardware. The installer and the package are the same code you can read at github.com/Aider-AI/aider.

</details>

<details>
<summary>Do I need to install Python first?</summary>

No. The PowerShell installer and the Mac and Linux equivalent pull Python 3.12 with uv when no compatible interpreter is found and put aider in its own environment. If you prefer to manage the environment yourself, Python 3.10 to 3.14 plus pip, pipx or uv works.

</details>

<details>
<summary>Which models does it support?</summary>

Claude, GPT, Gemini, DeepSeek, xAI, Groq, Cohere, OpenRouter, Azure, Vertex, Bedrock and any OpenAI-compatible endpoint, including Ollama, LM Studio and llama.cpp servers. GitHub Copilot subscriptions work as a provider too. Aider picks an edit format that suits each known model and you can force a different one with --edit-format.

</details>

<details>
<summary>Will it overwrite my work?</summary>

Every accepted edit is a git commit made after your own uncommitted changes are committed separately, so /undo drops the last aider change and git history shows exactly what it did. Running in a repository is strongly recommended for this reason. With --no-auto-commits you give that up and stage changes yourself.

</details>

<details>
<summary>What is the difference between ask and architect?</summary>

Ask mode only discusses the code and never edits. Architect mode does edit, but splits the job: the architect model writes a plan and an editor model converts the plan into file edits. The editors are usually cheaper and faster models, and you can set them with --architect and --editor-model.

</details>

<details>
<summary>Why not just add every file to the chat?</summary>

It costs tokens and makes results worse. The repository map already gives the model the symbols and signatures across the project, so adding only the files you expect to change is the documented approach. For wide mechanical changes you can still use a glob such as /add src/*.py or add a whole directory.

</details>

<details>
<summary>Can it work fully offline?</summary>

Yes, if you point it at a local model. aider --model ollama/qwen2.5-coder or --model lmstudio/... keeps prompts and code on your machine. Cloud models send the chat context to that provider, so check their data terms before using it on private code.

</details>

<details>
<summary>Does it run natively on Windows?</summary>

Yes. The PowerShell one-liner is a first class install path, and aider runs in Windows Terminal or PowerShell. WSL works too if you already live there. Git for Windows gives you git and the shell commands that /run and /test call, so install it on PATH.

</details>

<details>
<summary>What does the watch mode do to my files?</summary>

Nothing until you write a comment. With --watch-files, aider scans the repo for single line comments starting or ending with AI, AI!, or AI?. AI! triggers a change and AI? asks a question, and the comment stays in your file as a note. Without the flag aider never watches anything.

</details>

<details>
<summary>Where are settings and history stored?</summary>

Model, keys and flags go in .aider.conf.yml from your home directory, repo root or working directory, plus .env or environment variables for secrets. Chat history is saved per repository under the user data directory and can be restored with --restore-chat-history or --no-restore-chat-history. /save writes the commands that rebuild the current session, and /load runs them back.

</details>

<details>
<summary>Where can I download Aider 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Aider 2026 0.86.0 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: aider 2026 free download, aider 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_aider-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>


*Search tags: aider 2026 · aider 2026 free download · aider 2026 full version · aider 2026 offline installer · aider 2026 windows 11 · aider 2026 windows 10 · aider 2026 setup · aider 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the GPL-3.0 License. Copyright (c) 2026 Dmitri Sokolov.
