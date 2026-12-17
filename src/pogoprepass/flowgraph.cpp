// The Pogo prepass: reading the profiler's flow graph.
extern "C" {
    __declspec(dllimport) int __stdcall PogoDbReadFlowGraph(int last);
    __declspec(dllimport) void __stdcall PogoDbReadFlowGraphInfo();
}

// @ 0x10217970 exact
void __fastcall PogoPrepAdvanceFG()
{
    int last = 0;
    do {
        last = PogoDbReadFlowGraph(last);
    } while (last);
    PogoDbReadFlowGraphInfo();
}
