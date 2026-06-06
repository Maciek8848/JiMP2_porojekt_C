import javax.swing.*;
import javax.swing.border.EmptyBorder;
import java.awt.*;
import java.awt.image.BufferedImage;
import java.io.*;
import java.nio.*;
import java.util.*;
import java.util.concurrent.TimeUnit;

public class GraphVisualizer extends JFrame {
    private GraphPanel graphPanel;

    private File currentGraphFile;
    private AlgorithmPanel algorithmPanel;

    public GraphVisualizer() {
        setTitle("Wizualizacja Grafu");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(1200, 700);
        setLocationRelativeTo(null);

        JMenuBar menuBar = new JMenuBar();
        JMenu fileMenu = new JMenu("Plik");
        JMenuItem loadFileButton = new JMenuItem("Wczytaj plik");
        loadFileButton.addActionListener(e -> loadGraphFile());
        JMenuItem loadTextButton = new JMenuItem("Wczytaj graf tekstowy");
        loadTextButton.addActionListener(e -> loadGraph());
        JMenuItem loadBinaryButton = new JMenuItem("Wczytaj graf binarny");
        loadBinaryButton.addActionListener(e -> loadGraphBinary());
        JMenuItem saveButton = new JMenuItem("Zapisz jako PNG");
        saveButton.addActionListener(e -> saveGraph());
        fileMenu.add(loadFileButton);
        fileMenu.addSeparator();
        fileMenu.add(loadTextButton);
        fileMenu.add(loadBinaryButton);
        fileMenu.addSeparator();
        fileMenu.add(saveButton);
        menuBar.add(fileMenu);
        setJMenuBar(menuBar);

        JPanel mainPanel = new JPanel(new GridLayout(1, 2, 10, 10));
        graphPanel = new GraphPanel();
        mainPanel.add(graphPanel);
        
        algorithmPanel = new AlgorithmPanel(this, graphPanel);
        mainPanel.add(algorithmPanel);

        add(mainPanel);
        setVisible(true);
    }

    private void loadGraphFile() {
        JFileChooser fileChooser = new JFileChooser(".");
        if (fileChooser.showOpenDialog(this) == JFileChooser.APPROVE_OPTION) {
            currentGraphFile = fileChooser.getSelectedFile();
            graphPanel.loadGraph(currentGraphFile);
            algorithmPanel.setLoadedFile(currentGraphFile);
        }
    }

    public File getCurrentGraphFile() {
        return currentGraphFile;
    }

    private void loadGraph() {
        JFileChooser fileChooser = new JFileChooser(".");
        if (fileChooser.showOpenDialog(this) == JFileChooser.APPROVE_OPTION) {
            graphPanel.loadGraph(fileChooser.getSelectedFile());
        }
    }

    private void loadGraphBinary() {
        JFileChooser fileChooser = new JFileChooser(".");
        if (fileChooser.showOpenDialog(this) == JFileChooser.APPROVE_OPTION) {
            graphPanel.loadGraphBinary(fileChooser.getSelectedFile());
        }
    }

    private void saveGraph() {
        JFileChooser fileChooser = new JFileChooser(".");
        fileChooser.setSelectedFile(new File("graf.png"));
        if (fileChooser.showSaveDialog(this) == JFileChooser.APPROVE_OPTION) {
            graphPanel.saveAsPNG(fileChooser.getSelectedFile());
        }
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> new GraphVisualizer());
    }
}

class GraphPanel extends JPanel {
    private Map<Integer, Point2D> points = new HashMap<>();
    private java.util.List<Edge> edges = new ArrayList<>();

    public void loadGraphBinary(File file) {
        points.clear();
        edges.clear();

        try (RandomAccessFile raf = new RandomAccessFile(file, "r")) {
            byte[] buffer = new byte[4];
            
            // Read vertices count (little-endian)
            raf.readFully(buffer);
            int vertexCount = java.nio.ByteBuffer.wrap(buffer).order(java.nio.ByteOrder.LITTLE_ENDIAN).getInt();
            System.out.println("Wierzchołki: " + vertexCount);
            
            for (int i = 0; i < vertexCount; i++) {
                // Read id (int, little-endian)
                raf.readFully(buffer);
                int id = java.nio.ByteBuffer.wrap(buffer).order(java.nio.ByteOrder.LITTLE_ENDIAN).getInt();
                
                // Read x (double, little-endian)
                byte[] dbuf = new byte[8];
                raf.readFully(dbuf);
                double x = java.nio.ByteBuffer.wrap(dbuf).order(java.nio.ByteOrder.LITTLE_ENDIAN).getDouble();
                
                // Read y (double, little-endian)
                raf.readFully(dbuf);
                double y = java.nio.ByteBuffer.wrap(dbuf).order(java.nio.ByteOrder.LITTLE_ENDIAN).getDouble();
                
                points.put(id, new Point2D(x, y));
                if (i < 3) System.out.println("  V" + i + ": id=" + id + ", (" + x + ", " + y + ")");
            }

            // Read edges count (little-endian)
            raf.readFully(buffer);
            int edgeCount = java.nio.ByteBuffer.wrap(buffer).order(java.nio.ByteOrder.LITTLE_ENDIAN).getInt();
            System.out.println("Krawędzie: " + edgeCount);
            
            byte[] nameBuf = new byte[256];
            byte[] dbuf = new byte[8];
            
            for (int i = 0; i < edgeCount; i++) {
                // Skip 256-byte edge name
                raf.readFully(nameBuf);
                
                // Read fromId (int, little-endian)
                raf.readFully(buffer);
                int fromId = java.nio.ByteBuffer.wrap(buffer).order(java.nio.ByteOrder.LITTLE_ENDIAN).getInt();
                
                // Read toId (int, little-endian)
                raf.readFully(buffer);
                int toId = java.nio.ByteBuffer.wrap(buffer).order(java.nio.ByteOrder.LITTLE_ENDIAN).getInt();
                
                // Read weight (double, little-endian)
                raf.readFully(dbuf);
                double weight = java.nio.ByteBuffer.wrap(dbuf).order(java.nio.ByteOrder.LITTLE_ENDIAN).getDouble();
                
                edges.add(new Edge(fromId, toId));
                if (i < 3) System.out.println("  E" + i + ": " + fromId + " -> " + toId + " (weight=" + weight + ")");
            }
            System.out.println("Wczytano pomyślnie!");
        } catch (IOException e) {
            System.out.println("ERROR: " + e.getMessage());
            e.printStackTrace();
            JOptionPane.showMessageDialog(this, "Błąd czytania pliku binarnego: " + e.getMessage());
        }

        repaint();
    }

    public void loadGraph(File file) {
        points.clear();
        edges.clear();
        boolean readingEdges = false;

        try (BufferedReader br = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty()) continue;

                String[] allParts = line.split("\\s+");
                
                int start = 0;
                if (allParts.length > 0 && allParts[0].endsWith(".")) {
                    start = 1;
                }
                
                String[] parts = new String[allParts.length - start];
                System.arraycopy(allParts, start, parts, 0, parts.length);
                
                if (parts.length < 1) continue;

                if (parts.length >= 2 && parts[0].equals("#") && parts[1].equals("edges")) {
                    readingEdges = true;
                    continue;
                }

                if (!readingEdges && parts.length >= 3) {
                    try {
                        int id = Integer.parseInt(parts[0]);
                        double x = Double.parseDouble(parts[1]);
                        double y = Double.parseDouble(parts[2]);
                        points.put(id, new Point2D(x, y));
                    } catch (NumberFormatException ignored) {
                    }
                } else if (readingEdges && parts.length >= 3) {
                    try {
                        int p1 = Integer.parseInt(parts[1]);
                        int p2 = Integer.parseInt(parts[2]);
                        edges.add(new Edge(p1, p2));
                    } catch (NumberFormatException ignored) {
                    }
                }
            }
        } catch (IOException e) {
            JOptionPane.showMessageDialog(this, "Błąd: " + e.getMessage());
        }

        repaint();
    }

    @Override
    protected void paintComponent(Graphics g) {
        super.paintComponent(g);
        Graphics2D g2d = (Graphics2D) g;

        if (points.isEmpty()) return;

        double minX = points.values().stream().mapToDouble(p -> p.x).min().orElse(0);
        double maxX = points.values().stream().mapToDouble(p -> p.x).max().orElse(1);
        double minY = points.values().stream().mapToDouble(p -> p.y).min().orElse(0);
        double maxY = points.values().stream().mapToDouble(p -> p.y).max().orElse(1);

        double rangeX = maxX - minX == 0 ? 1 : maxX - minX;
        double rangeY = maxY - minY == 0 ? 1 : maxY - minY;

        int padding = 40;
        int width = getWidth() - 2 * padding;
        int height = getHeight() - 2 * padding;

        g2d.setColor(Color.BLACK);
        for (Edge e : edges) {
            Point2D p1 = points.get(e.p1);
            Point2D p2 = points.get(e.p2);
            if (p1 != null && p2 != null) {
                int x1 = padding + (int) ((p1.x - minX) / rangeX * width);
                int y1 = padding + height - (int) ((p1.y - minY) / rangeY * height);
                int x2 = padding + (int) ((p2.x - minX) / rangeX * width);
                int y2 = padding + height - (int) ((p2.y - minY) / rangeY * height);
                g2d.drawLine(x1, y1, x2, y2);
            }
        }

        g2d.setColor(Color.BLUE);
        for (Point2D p : points.values()) {
            int x = padding + (int) ((p.x - minX) / rangeX * width);
            int y = padding + height - (int) ((p.y - minY) / rangeY * height);
            g2d.fillOval(x - 4, y - 4, 8, 8);
        }
    }

    static class Point2D {
        double x, y;
        Point2D(double x, double y) {
            this.x = x;
            this.y = y;
        }
    }

    static class Edge {
        int p1, p2;
        Edge(int p1, int p2) {
            this.p1 = p1;
            this.p2 = p2;
        }
    }

    public void saveAsPNG(File file) {
        if (points.isEmpty()) {
            JOptionPane.showMessageDialog(null, "Brak grafu do zapisania!");
            return;
        }

        int width = getWidth();
        int height = getHeight();
        BufferedImage image = new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
        Graphics2D g2d = image.createGraphics();

        paintToGraphics(g2d, width, height);
        g2d.dispose();

        try {
            javax.imageio.ImageIO.write(image, "png", file);
            JOptionPane.showMessageDialog(null, "Graf zapisany: " + file.getAbsolutePath());
        } catch (IOException e) {
            JOptionPane.showMessageDialog(null, "Błąd zapisu: " + e.getMessage());
        }
    }

    private void paintToGraphics(Graphics2D g2d, int width, int height) {
        g2d.setColor(Color.WHITE);
        g2d.fillRect(0, 0, width, height);

        if (points.isEmpty()) return;

        double minX = points.values().stream().mapToDouble(p -> p.x).min().orElse(0);
        double maxX = points.values().stream().mapToDouble(p -> p.x).max().orElse(1);
        double minY = points.values().stream().mapToDouble(p -> p.y).min().orElse(0);
        double maxY = points.values().stream().mapToDouble(p -> p.y).max().orElse(1);

        double rangeX = maxX - minX == 0 ? 1 : maxX - minX;
        double rangeY = maxY - minY == 0 ? 1 : maxY - minY;

        int padding = 40;
        int w = width - 2 * padding;
        int h = height - 2 * padding;

        g2d.setColor(Color.BLACK);
        for (Edge e : edges) {
            Point2D p1 = points.get(e.p1);
            Point2D p2 = points.get(e.p2);
            if (p1 != null && p2 != null) {
                int x1 = padding + (int) ((p1.x - minX) / rangeX * w);
                int y1 = padding + h - (int) ((p1.y - minY) / rangeY * h);
                int x2 = padding + (int) ((p2.x - minX) / rangeX * w);
                int y2 = padding + h - (int) ((p2.y - minY) / rangeY * h);
                g2d.drawLine(x1, y1, x2, y2);
            }
        }

        g2d.setColor(Color.BLUE);
        for (Point2D p : points.values()) {
            int x = padding + (int) ((p.x - minX) / rangeX * w);
            int y = padding + h - (int) ((p.y - minY) / rangeY * h);
            g2d.fillOval(x - 4, y - 4, 8, 8);
        }
    }
}
