"""Check the project's inline Markdown links, HTML images and heading fragments."""

import re
from pathlib import Path
from urllib.parse import unquote, urlsplit

ROOT = Path(__file__).resolve().parents[2]
LINK = re.compile(r"""\]\(([^)\s]+)\)|\b(?:src|href)=["']([^"']+)["']""")
HEADING = re.compile(r"^#{1,6} (.+)$", re.MULTILINE)
FENCE = re.compile(r"^```.*?^```[ \t]*$", re.MULTILINE | re.DOTALL)


def headings(text):
    for title in HEADING.findall(text):
        title = re.sub(r"\[([^]]+)\]\([^)]+\)", r"\1", title)
        yield re.sub(r"[^\w -]", "", title.lower()).strip().replace(" ", "-")


def resolve(source, url):
    parts = urlsplit(url)
    if parts.scheme in ("http", "https", "mailto"):
        return None
    if parts.scheme or parts.netloc or parts.path.startswith("/"):
        raise ValueError("use a relative path")
    target = source.parent / unquote(parts.path) if parts.path else source
    target = target.resolve()
    target.relative_to(ROOT)
    # Windows resolves incorrectly cased paths. GitHub and Linux require exact case.
    for path in (target, *target.parents):
        if path == ROOT:
            break
        if not path.exists() or path.name not in {p.name for p in path.parent.iterdir()}:
            raise ValueError("missing or incorrectly cased path")
    if parts.fragment:
        page = target / "README.md" if target.is_dir() else target
        if unquote(parts.fragment) not in headings(page.read_text(encoding="utf-8")):
            raise ValueError("missing heading")
    return target


def main():
    pages = [ROOT / "README.md"]
    for folder in ("docs", "hardware", "firmware", "tests"):
        pages.extend((ROOT / folder).rglob("*.md"))
    errors = []
    checked = 0
    for page in pages:
        text = FENCE.sub("", page.read_text(encoding="utf-8"))
        for match in LINK.finditer(text):
            url = match.group(1) or match.group(2)
            try:
                if resolve(page, url) is not None:
                    checked += 1
            except (ValueError, OSError) as error:
                errors.append(f"{page.relative_to(ROOT)}: {url} ({error})")
    if errors:
        raise SystemExit("\n".join(errors))
    print(f"Checked {checked} local references across {len(pages)} Markdown files.")


if __name__ == "__main__":
    main()
