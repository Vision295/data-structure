import os 
from random import randint, sample, shuffle, random
import string
import subprocess
import networkx as nx
try:
    from tqdm import tqdm
except ImportError:
    tqdm = lambda x, *a, **k: x

VERBOSE = True

def main():
    number_of_iterations = 1000
    test_task1(number_of_iterations)
    test_task2(number_of_iterations)
    test_task3(number_of_iterations)


def test_task1(number_of_iterations, bin = "./task1.exe"):
    if(not os.path.exists(bin)):
        print(f"file {bin} not found!\n")
        return
    for _ in tqdm(range(number_of_iterations)):
        number_of_vertices = randint(5,100)
        g = nx.DiGraph()
        g.add_nodes_from(range(1,number_of_vertices+1))
        for _ in range(randint(number_of_vertices,number_of_vertices*(number_of_vertices-1))):
            edge = sample(list(range(1,number_of_vertices+1)),2)
            g.add_edge(edge[0],edge[1])
        number_of_edges = len(g.edges())
        s = randint(1,number_of_vertices)
        i = f"{number_of_vertices} {number_of_edges}\n"
        i += "\n".join([f"{e[0]} {e[1]}" for e in g.edges()])
        i += f"\n{s}\n"
        SCC = list(nx.strongly_connected_components(g))
        component_list = sorted([str(" ".join(map(str,sorted(list(c))))) for c in SCC],key=lambda x:int(x.split(" ")[0]))
        SCC_str = f"{len(component_list)}\n"+"\n".join(component_list)
        reach = sorted(list(nx.descendants(g, s)|{s}))
        Reach_str = f"{len(reach)}\n"+" ".join(map(str,reach))
        o = SCC_str+"\n"+Reach_str+"\n"
        if(not test(bin,i,o)):
            print(f"ERROR {bin}\n")
            break
    else:
        print(f"SUCCESS {bin}\n")


def test_task2(number_of_iterations, bin = "./task2.exe"):
    if(not os.path.exists(bin)):
        print(f"file {bin} not found!\n")
        return
    for _ in tqdm(range(number_of_iterations)):
        number_of_vertices = randint(5,100)
        g = nx.DiGraph()
        g.add_nodes_from(range(1,number_of_vertices+1))
        order = list(range(number_of_vertices))
        shuffle(order)
        for _ in range(randint(number_of_vertices,number_of_vertices*(number_of_vertices-1))):
            edge = sample(list(range(1,number_of_vertices+1)),2)
            if(order[edge[0]-1]<order[edge[1]-1]):
                g.add_edge(edge[0],edge[1])
        number_of_edges = len(g.edges())
        i = f"{number_of_vertices} {number_of_edges}\n"
        i += "\n".join([f"{e[0]} {e[1]}" for e in g.edges()])
        g_T = g.reverse()    
        o = f"{sum([(len(nx.descendants(g, n))+len(nx.descendants(g_T, n)))==number_of_vertices-1 for n in range(1,number_of_vertices+1) ])}\n"
        if(not test(bin,i,o)):
            print(f"ERROR {bin}\n")
            break
    else:
        print(f"SUCCESS {bin}\n")


def test_task3(number_of_iterations, bin = "./task3.exe"):
    if(not os.path.exists(bin)):
        print(f"file {bin} not found!\n")
        return
    

    def generate_dijkstra_graph(
        min_nodes=10,
        max_nodes=100,
        max_weight=2**16 - 1,
        p_extra_edge=0.2,
    ):
        n = randint(min_nodes, max_nodes)

        G = nx.DiGraph()
        G.add_nodes_from(range(1,n+1))

        # --- Step 1: Build guaranteed path from 0 → ... → n-1 ---
        path_nodes = list(range(2,n))
        shuffle(path_nodes)
        path_nodes = [1]+path_nodes[:randint(1,n-2)]+[n]

        for u, v in zip(path_nodes[:-1], path_nodes[1:]):
            w = randint(0, max_weight)
            G.add_edge(u, v, weight=w)
            G.add_edge(v, u, weight=w)

        # --- Step 2: Add additional random edges ---
        for u in range(1,n+1):
            for v in range(1,n+1):
                if u != v and abs(u-v) != n-1 and random() < p_extra_edge:
                    w = randint(0, max_weight)
                    G.add_edge(u, v, weight=w)
                    G.add_edge(v, u, weight=w)
        return G

    def build_layered_graph(G):
        try:
            unweighted_path = nx.shortest_path(G, source=1, target=max(G.nodes()))
        except nx.NetworkXNoPath:
            raise ValueError("G must have at least one path from 0 to n-1.")

        L = len(unweighted_path) - 1 
        k = randint(0, L)
        Gp = nx.DiGraph()
        layers = k + 1
        for i in range(layers):
            for x in G.nodes():
                Gp.add_node((x, i))
        for i in range(layers):
            for a, b, data in G.edges(data=True):
                w = data["weight"]
                Gp.add_edge((a, i), (b, i), weight=w)
        for i in range(layers - 1):
            for x in G.nodes():
                Gp.add_edge((x, i), (x, i + 1), weight=0)
            for a, b, data in G.edges(data=True):
                w = data["weight"]
                Gp.add_edge((a, i), (b, i+1), weight=0)
        start = (1, 0)
        target = (max(G.nodes()), k)

        dist, path = nx.single_source_dijkstra(Gp, start, target)

        return Gp, k, dist, path
    zero_counter = 0
    for _ in tqdm(range(number_of_iterations)):
        G = generate_dijkstra_graph(min_nodes= 5, max_nodes= 100)
        G_prime, K, distance, path = build_layered_graph(G)
        dedup_edges = [e for e in G.edges(data=True) if e[0]<e[1]]
        i = f"{len(G.nodes())} {len(dedup_edges)} {K}\n"
        i += "\n".join([f"{a} {b} {data["weight"]}" for a, b, data in dedup_edges])
        o = f"{distance}\n"
        if distance == 0:
            zero_counter+=1
        if(not test(bin,i,o)):
            print(f"ERROR {bin}\n")
            break
    else:
        print(f"SUCCESS {bin}\n")
        if VERBOSE:
            print(f"{zero_counter}/{number_of_iterations} where 0")

def test(bin, i, o):
    with open("./in", 'w') as infile:
        infile.write(i)
    with open("./in", 'r') as infile, open("./out", 'w') as outfile:
        process = subprocess.run([bin], stdin=infile, stdout=outfile, text=True)
        if process.returncode != 0:
            print(f"Execution failed with return code {process.returncode}")
            raise ValueError()
            return False
    with open("./out", 'r') as outfile:
        r = ""
        for line in outfile.readlines():
            r += line.strip()+"\n"
        if r == o:
            return True
        if VERBOSE:
            print(f"\n{r}\n is not\n{o}")
            with open("python_out.txt", 'w') as out:
                out.write(o.strip())
            with open("cpp_out.txt", 'w') as out:
                out.write(r.strip())
        raise ValueError()
        return False
    

if __name__ == "__main__":

    main()

