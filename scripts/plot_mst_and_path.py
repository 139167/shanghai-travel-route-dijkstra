import networkx as nx
import matplotlib.pyplot as plt

G = nx.Graph()
G.add_weighted_edges_from([(0, 1, 67), (0, 2, 28), (0, 3, 27), (0, 5, 98), (0, 8, 129), (0, 9, 73), (0, 10, 159), (0, 11, 71),
                           (1, 9, 76), (1, 11, 98),
                           (2, 3, 19), (2, 5, 96), (2, 9, 75), (2, 11, 70),
                           (3, 5, 68), (3, 8, 122), (3, 9, 71), (3, 11, 57),
                           (4, 5, 67), (4, 6, 127), (4, 7, 37), (4, 8, 121),
                           (5, 2, 96), (5, 3, 68), (5, 4, 67), (5, 6, 43), (5, 7, 117), (5, 8, 96), (5, 9, 140), (5, 11, 111),
                           (6, 4, 127), (6, 5, 43), (6, 9, 176),
                           (7, 4, 37), (7, 5, 117),
                           (8, 3, 122), (8, 4, 121), (8, 5, 96),
                           (9, 1, 76), (9, 2, 75), (9, 3, 71), (9, 5, 140), (9, 10, 88), (9, 11, 97),
                           (10, 0, 159), (10, 9, 88),
                           (11, 0, 71), (11, 1, 98), (11, 2, 70), (11, 3, 57), (11, 5, 111), (11, 9, 97)])

OG = nx.minimum_spanning_tree(G)

def animate_path(path, graph):
    fig, ax = plt.subplots()
    pos = nx.spring_layout(graph)
    nx.draw(graph, pos, with_labels=True, node_color='lightblue', node_size=500, font_size=11)
    nx.draw_networkx_edges(graph, pos, edgelist=path, edge_color='red', width=3)

    # Adding weights to the edges
    labels = nx.get_edge_attributes(graph, 'weight')
    nx.draw_networkx_edge_labels(graph, pos, edge_labels=labels, font_size=11)
    plt.show()

def short(Source, Target, graph):
    shortest_path = nx.dijkstra_path(graph, source = Source, target = Target)
    print("Shortest Path:", shortest_path)

    shortest_path_length = nx.dijkstra_path_length(graph, source = Source, target = Target)
    print("Shortest Path Length:", shortest_path_length)

    path_edges = [(shortest_path[i], shortest_path[i + 1]) for i in range(len(shortest_path) - 1)]
    animate_path(path_edges, graph)

def get_choice():
    while True:
        try:
            Source = int(input("Source = "))
            Target = int(input("Target = "))
            # 起终点必须在 0..11 之间且不能相同
            if 0 <= Source <= 11 and 0 <= Target <= 11 and Target != Source:
                return Source, Target
            print("Invalid choice: nodes must be in 0-11 and must differ\n")
        except ValueError:
            print("Invalid input: please enter an integer\n")
        
def dijkstra():
    print("Choices are both from Node 0 to Node 11")
    print("Invaild Choice will be rejected when Node aren't from 0 - 11, if you input the same value, it will act the same as before\n")
    
    source, target = get_choice()
    short(Source = source, Target = target, graph = G)
    
if __name__ == "__main__":
    dijkstra()