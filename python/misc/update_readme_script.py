import json
from pathlib import Path

README_PATH = Path("README.md")
JSON_PATH = Path("learning-models.json")

START_MARKER = "<!-- LEARNING_MODELS_START -->"
END_MARKER = "<!-- LEARNING_MODELS_END -->"


def build_section(models: list[dict]) -> str:
    learning_models = [m for m in models if m.get("category") == "learning-models"]
    mindtools = [m for m in models if m.get("category") == "mindtools"]

    lines = [
        START_MARKER,
        "> **Start Here:** The [**Train of Thought Synthesis (TOTS)**](https://github.com/devservice-ora/AI/blob/main/Train_of_Thought%20Synthesis_Learning_Model.md) learning model is the foundational hub connecting the 2026 AI learning models and *MindTools* frameworks below.",
        "",
        "#### Quick-Reference Ecosystem Map (2026)",
        "",
        "| Acronym | Model / Framework | Category | Year |",
        "| :--- | :--- | :--- | :---: |",
    ]

    for m in models:
        cat_label = "Learning Model" if m.get("category") == "learning-models" else "MindTools"
        lines.append(
            f"| **{m.get('acronym', '')}** | [{m['title']}]({m['url']}) | {cat_label} | {m.get('year', '')} |"
        )

    lines.extend(["", "#### Learning Models (2026)", ""])
    for m in learning_models:
        acronym = f" **(`{m['acronym']}`)**" if m.get("acronym") else ""
        lines.append(
            f"* [**{m['title']}**]({m['url']}){acronym} *New* {m.get('year', '')} — {m.get('description', '')}"
        )

    lines.extend(["", "#### MindTools & Evaluation Frameworks (2026)", ""])
    for m in mindtools:
        acronym = f" **(`{m['acronym']}`)**" if m.get("acronym") else ""
        lines.append(
            f"* [**{m['title']}**]({m['url']}){acronym} *New* {m.get('year', '')} — {m.get('description', '')}"
        )

    lines.append(END_MARKER)
    return "\n".join(lines)


def main() -> None:
    models = json.loads(JSON_PATH.read_text(encoding="utf-8"))
    readme = README_PATH.read_text(encoding="utf-8")

    if START_MARKER not in readme or END_MARKER not in readme:
        raise ValueError(
            f"Add {START_MARKER} and {END_MARKER} around the generated area in README.md."
        )

    before, rest = readme.split(START_MARKER, maxsplit=1)
    _, after = rest.split(END_MARKER, maxsplit=1)

    updated = f"{before}{build_section(models)}{after}"
    README_PATH.write_text(updated, encoding="utf-8")


if __name__ == "__main__":
    main()