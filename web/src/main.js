import "./style.css";
import { EditorView, basicSetup } from "codemirror";
import { EditorState } from "@codemirror/state";
import { oneDark } from "@codemirror/theme-one-dark";
import { javascript } from "@codemirror/lang-javascript";

// Create initial document
const startDoc = `var i = 0
print i+2
if i < 0
  print "i is less then 0"
end
loop i < 10
  set i = 1
end
func add a
  return a + 1
end
print [add i]`;
// Configure the editor state
let myTheme = EditorView.theme(
  {
    "&": {
      color: "white",
      backgroundColor: "#034",
    },
    ".cm-content": {
      caretColor: "#0e9",
    },
    "&.cm-focused .cm-cursor": {
      borderLeftColor: "#0e9",
    },
    "&.cm-focused .cm-selectionBackground, ::selection": {
      backgroundColor: "#074",
    },
    ".cm-gutters": {
      backgroundColor: "#045",
      color: "#ddd",
      border: "none",
    },
  },
  { dark: true }
);
const state = EditorState.create({
  doc: startDoc,
  extensions: [basicSetup, javascript(), oneDark],
});

// Mount the editor
const view = new EditorView({
  state,
  parent: document.getElementById("editor"),
  extensions: [myTheme],
});

// Example: Access editor value
let getCode = () => {
  return view.state.doc.toString();
};

let run = null;

Module.onRuntimeInitialized = () => {
  run = Module.cwrap("run", null, ["string"], ["string"]);
  // run("print 1");

  // const Lexer = Module.cwrap("Lexer", "number", ["string", "number"]);
  // const code = `1+1`;
  // const len = code.length + 1;
  // const ptr = Module._malloc(len);
  // Module.stringToUTF8(code, ptr, len);
  // const tokensPtr = Lexer(ptr, 0); // adjust args to match your real signature
  // console.log("Lexer returned pointer:", tokensPtr);
  // Module._free(ptr);
};

document.querySelector(".run").onclick = () => {
  if (run == null) {
    return;
  }
  consoleEl.innerHTML = "";
  console.log(getCode());
  let code = String(getCode());
  run(code);
};
