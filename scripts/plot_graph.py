# What the hell is the diagram !!!
# Holy Moly !

import matplotlib.pyplot as plt
import networkx as nx

G2 = nx.Graph()
G2.add_weighted_edges_from([(0, 1, 67), (0, 2, 28), (0, 3, 27), (0, 5, 98), (0, 8, 129), (0, 9, 73), (0, 10, 159), (0, 11, 71), (1, 9, 76), (1, 11, 98), (2, 3, 19), (2, 5, 96), (2, 9, 75), (2, 11, 70), (3, 5, 68), (3, 8, 122), (3, 9, 71), (3, 11, 57), (4, 5, 67), (4, 6, 127), (4, 7, 37), (4, 8, 121), (5, 2, 96), (5, 3, 68), (5, 4, 67), (5, 6, 43), (5, 7, 117), (5, 8, 96), (5, 9, 140), (5, 11, 111), (6, 4, 127), (6, 5, 43), (6, 9, 176), (7, 4, 37), (7, 5, 117), (8, 3, 122), (8, 4, 121), (8, 5, 96), (9, 1, 76), (9, 2, 75), (9, 3, 71), (9, 5, 140), (9, 10, 88), (9, 11, 97), (10, 0, 159), (10, 9, 88), (11, 0, 71), (11, 1, 98), (11, 2, 70), (11, 3, 57), (11, 5, 111), (11, 9, 97)])
print(G2)

pos = nx.spring_layout(G2)
nx.draw(G2, pos, with_labels=True, alpha=0.5)
labels = nx.get_edge_attributes(G2, 'weight')
nx.draw_networkx_edge_labels(G2, pos, edge_labels=labels, font_size=10)
plt.show()