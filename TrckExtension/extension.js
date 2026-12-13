const vscode = require("vscode");
const fs = require("fs");
const path = require("path");

const directory = "C:/Users/HP/Desktop/testing";
const sourcePath = path.join(directory, "test.trck");
const highlightPath = path.join(directory, "tklights.out");

function activate(context)
{
    console.log("Trck extension activated");

  const colors = [
    "#919191", // 0 Punctuation
    "#dbe5ea", // 1 Runtime name
    "#d36928", // 2 Compile-time operator
    "#1b5c91", // 3 Runtime operator
    "#DCDCAA", // 4 Compile-time name
    "#F44747"  // 5 Implicit empty node
];

    const decorations = colors.map(color =>
        vscode.window.createTextEditorDecorationType({
            color: color
        })
    );

    context.subscriptions.push(...decorations);

    function normalizePath(p)
    {
        return path.normalize(p).toLowerCase();
    }

    function update(editor)
    {
        if (!editor || editor.document.languageId !== "trck")
            return;

        if (normalizePath(editor.document.fileName) !==
            normalizePath(sourcePath))
            return;

        let highlights;

        try
        {
            highlights = JSON.parse(
                fs.readFileSync(highlightPath, "utf8")
                    .replace(/^\uFEFF/, "")
            );

            if (!Array.isArray(highlights))
                throw new Error("Expected an array of highlights");

            console.log("Loaded highlights:", highlights.length);
        }
        catch (error)
        {
            console.error("Failed to load highlights:", error);
            return;
        }

        const ranges = colors.map(() => []);
        const document = editor.document;
        const length = document.getText().length;

        let applied = 0;

        for (const h of highlights)
        {
            if (!Number.isInteger(h.from) ||
                !Number.isInteger(h.to) ||
                !Number.isInteger(h.color) ||
                h.from < 0 ||
                h.to <= h.from ||
                h.to > length ||
                h.color < 0 ||
                h.color >= colors.length)
                continue;

            const range = new vscode.Range(
                document.positionAt(h.from),
                document.positionAt(h.to)
            );

            ranges[h.color].push(range);
            ++applied;
        }

        for (let i = 0; i < decorations.length; ++i)
        {
            editor.setDecorations(
                decorations[i],
                ranges[i]
            );
        }

        console.log("Applied highlights:", applied);
    }

    function updateAll()
    {
        for (const editor of vscode.window.visibleTextEditors)
            update(editor);
    }

    const watcher = vscode.workspace.createFileSystemWatcher(
        new vscode.RelativePattern(directory, "tklights.out")
    );

    let timer;

    function scheduleUpdate()
    {
        clearTimeout(timer);
        timer = setTimeout(updateAll, 100);
    }

    function clearHighlights()
    {
        for (const editor of vscode.window.visibleTextEditors)
        {
            for (const decoration of decorations)
                editor.setDecorations(decoration, []);
        }
    }

    context.subscriptions.push(
        watcher,
        watcher.onDidCreate(scheduleUpdate),
        watcher.onDidChange(scheduleUpdate),
        watcher.onDidDelete(clearHighlights),

        vscode.window.onDidChangeVisibleTextEditors(updateAll),

        {
            dispose: () => clearTimeout(timer)
        }
    );

    updateAll();
}

module.exports = { activate };