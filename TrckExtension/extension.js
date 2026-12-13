const vscode = require("vscode");
const fs = require("fs");
const path = require("path");

const directory = "C:/Users/HP/Desktop/testing";
const sourcePath = path.join(directory, "test.trck");
const highlightPath = path.join(directory, "tklights.out");
const lowlightPath = path.join(directory, "tklowlights.out");

function activate(context)
{
    console.log("Trck extension activated");

    const highlightStyles = [
        { color: "#919191" }, // Punctuation
        { color: "#dbe5ea" }, // Runtime name
        { color: "#d36928" }, // Compile-time operator
        { color: "#1b5c91" }, // Runtime operator
        { color: "#DCDCAA" }, // Compile-time name
        { color: "#5a5a5a" }, // Comment
        { color: "#b5cea8" }  // Numeric literal
    ];

    const lowlightStyles = [
        {
            backgroundColor: "rgba(255, 60, 60, 0.24)"
        } // ExpressionClumb
    ];

    const highlights = highlightStyles.map(style =>
        vscode.window.createTextEditorDecorationType(style)
    );

    const lowlights = lowlightStyles.map(style =>
        vscode.window.createTextEditorDecorationType(style)
    );

    context.subscriptions.push(...highlights, ...lowlights);

    function normalizePath(p)
    {
        return path.normalize(p).toLowerCase();
    }

    function isTrckEditor(editor)
    {
        return editor &&
            editor.document.languageId === "trck" &&
            normalizePath(editor.document.fileName) ===
            normalizePath(sourcePath);
    }

    function applyDecorations(editor, filePath, decorations)
    {
        let entries;

        try
        {
            entries = JSON.parse(
                fs.readFileSync(filePath, "utf8")
                    .replace(/^\uFEFF/, "")
            );

            if (!Array.isArray(entries))
                throw new Error("Expected an array");
        }
        catch (error)
        {
            console.error("Failed to load:", filePath, error);
            return;
        }

        const ranges = decorations.map(() => []);
        const document = editor.document;
        const length = document.getText().length;

        let applied = 0;

        for (const h of entries)
        {
            if (!Number.isInteger(h.from) ||
                !Number.isInteger(h.to) ||
                !Number.isInteger(h.color) ||
                h.from < 0 ||
                h.to <= h.from ||
                h.to > length ||
                h.color < 0 ||
                h.color >= decorations.length)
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

        console.log("Applied decorations:", filePath, applied);
    }

    function update(editor)
    {
        if (!isTrckEditor(editor))
            return;

        applyDecorations(editor, highlightPath, highlights);
        applyDecorations(editor, lowlightPath, lowlights);
    }

    function updateAll()
    {
        for (const editor of vscode.window.visibleTextEditors)
            update(editor);
    }

    function clearDecorations(decorations)
    {
        for (const editor of vscode.window.visibleTextEditors)
        {
            if (!isTrckEditor(editor))
                continue;

            for (const decoration of decorations)
                editor.setDecorations(decoration, []);
        }
    }

    let timer;

    function scheduleUpdate()
    {
        clearTimeout(timer);
        timer = setTimeout(updateAll, 100);
    }

    function watchOutput(fileName, decorations)
    {
        const watcher = vscode.workspace.createFileSystemWatcher(
            new vscode.RelativePattern(directory, fileName)
        );

        context.subscriptions.push(
            watcher,
            watcher.onDidCreate(scheduleUpdate),
            watcher.onDidChange(scheduleUpdate),
            watcher.onDidDelete(() =>
                clearDecorations(decorations))
        );
    }

    watchOutput("tklights.out", highlights);
    watchOutput("tklowlights.out", lowlights);

    context.subscriptions.push(
        vscode.window.onDidChangeVisibleTextEditors(updateAll),
        {
            dispose: () => clearTimeout(timer)
        }
    );

    updateAll();
}

module.exports = { activate };