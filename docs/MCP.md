# Using an AI agent through MCP

`portal/mcp_server.py` gives an AI agent the portal as a set of tools, so it doesn't have to work out the web
page. It works with any MCP client: Claude Code, Claude Desktop, Cursor, VS Code, OpenCode and others.

Claude Code is included with a Claude Pro or Max plan, so this needs no API key or API credits: see
[CONTRIBUTING.md](CONTRIBUTING.md#using-a-claude-pro-or-max-plan-no-api-key-needed).

| Tool | What it does |
|---|---|
| `portal_status` | how far the project is (the PC game first) and whether this computer is set up to compile |
| `list_functions` | a page of functions: PC or the other versions, by size, list and order |
| `next_function` | the first function in a list that nobody else is working on |
| `get_function` | disassembly, the game's bytes, compiler flags, starter C++, names and hints |
| `claim` | claim a function (checked with everyone else's claims when the shared claim list is set up) |
| `compile` | compile C++ with the game's compiler and compare: MATCH, or the bytes that differ, and which flag set (`/G6` or `/G7`) gave the result; both are tried every time |
| `save_and_release` | keep the best code so far and free the claim |

The rules are the portal's. A match is the compiler's verdict, and it is recorded under your name on your
computer. Nothing is sent to GitHub by the agent: you press **Submit your work** when you are done.

## Setting it up

1. Start the portal (`START_PORTAL.bat`, or `python portal/decomp_portal_server.py`) and sign in once with
   your name and PIN.
2. Add the server to your MCP client. It needs your portal name and PIN in its environment
   (`SCARFACE_USER`, `SCARFACE_PIN`). Those stay in your client's settings on your computer; never put them in
   a file in this repository.

**Claude Code**, from the repository folder:

```
claude mcp add scarface-decomp -e SCARFACE_USER=YourName -e SCARFACE_PIN=YourPin -- python portal/mcp_server.py
```

**Claude Desktop, Cursor and most others** take a JSON block like this (Claude Desktop:
`claude_desktop_config.json`; Cursor: `.cursor/mcp.json`). Use the full path to `mcp_server.py`:

```json
{
  "mcpServers": {
    "scarface-decomp": {
      "command": "python",
      "args": ["C:/Users/you/Desktop/scarface_decomp/portal/mcp_server.py"],
      "env": { "SCARFACE_USER": "YourName", "SCARFACE_PIN": "YourPin" }
    }
  }
}
```

**VS Code** (`.vscode/mcp.json`) uses `"servers"` in place of `"mcpServers"`, with `"type": "stdio"`.

Optional settings: `SCARFACE_PORTAL` when the portal runs on another port or computer (default
`http://127.0.0.1:8085`), and `SCARFACE_TOOL`, what the "Made with" line credits (say which model it is).

3. Tell the agent: *"Read AGENTS.md, then use the scarface-decomp tools to match small PC functions."*

## Several people, several agents

Every portal checks the shared claim list ([services/claims](../services/claims/README.md)) before it
claims, so two people's agents never work on the same function. A function someone else holds shows as
claimed by them "(elsewhere)", and `next_function` skips it.
