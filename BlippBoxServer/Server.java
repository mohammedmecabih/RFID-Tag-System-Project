import com.sun.net.httpserver.HttpServer;
import com.sun.net.httpserver.HttpHandler;
import com.sun.net.httpserver.HttpExchange;

import java.io.*;
import java.net.InetSocketAddress;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Paths;

public class Server {

    public static void main(String[] args) throws Exception {
        

        int port = 8080;

        HttpServer server = HttpServer.create(new InetSocketAddress(port), 0);
        server.createContext("/", new IndexHandler());
        server.createContext("/rfid", new RfidHandler());
        server.createContext("/logs", new LogsHandler());
        server.setExecutor(null);
        server.start();

        System.out.println(" RFID-server startad på port " + port);
    }

    // ================= POST /rfid =================
    static class RfidHandler implements HttpHandler {

        @Override
        public void handle(HttpExchange exchange) throws IOException {
           System.out.println("IndexHandler körs");
            if (!exchange.getRequestMethod().equalsIgnoreCase("POST")) {
                exchange.sendResponseHeaders(405, -1);
                return;
            }

            String data = new String(
                    exchange.getRequestBody().readAllBytes(),
                    StandardCharsets.UTF_8
            );

            RfidLogger.log(data);

            System.out.println("📥 Data från ESP32: " + data);

            String response = "UID mottagen";
            exchange.sendResponseHeaders(200, response.length());
            exchange.getResponseBody().write(response.getBytes());
            exchange.close();
        }
    }

    // ================= GET /logs =================
    static class LogsHandler implements HttpHandler {

        @Override
        public void handle(HttpExchange exchange) throws IOException {

            if (!exchange.getRequestMethod().equalsIgnoreCase("GET")) {
                exchange.sendResponseHeaders(405, -1);
                return;
            }

            File file = new File("rfid_log.csv");

            if (!file.exists()) {
                String response = "Ingen data ännu.";
                exchange.sendResponseHeaders(200, response.length());
                exchange.getResponseBody().write(response.getBytes());
                exchange.close();
                return;
            }

            String content = Files.readString(Paths.get("rfid_log.csv"));

            exchange.getResponseHeaders().add("Content-Type", "text/plain");
            exchange.sendResponseHeaders(200, content.length());
            exchange.getResponseBody().write(content.getBytes());
            exchange.close();
        }
    }

    static class IndexHandler implements HttpHandler {
  @Override
public void handle(HttpExchange exchange) throws IOException {

    System.out.println("IndexHandler start");

    try {

        File file = new File("index.html");

        if (!file.exists()) {
            String response = "index.html saknas";
            exchange.sendResponseHeaders(404, response.length());
            exchange.getResponseBody().write(response.getBytes());
            exchange.close();
            return;
        }

        String content = new String(
                java.nio.file.Files.readAllBytes(file.toPath()),
                StandardCharsets.UTF_8
        );

        System.out.println("HTML läst");

       exchange.getResponseHeaders().add("Content-Type","text/html; charset=UTF-8");

        byte[] data = content.getBytes(StandardCharsets.UTF_8);

        exchange.sendResponseHeaders(200, data.length);
        exchange.getResponseBody().write(data);

        System.out.println("Svar skickat");

        exchange.close();

    } catch (Exception e) {
        e.printStackTrace();
    }
}
}
}













/*import com.sun.net.httpserver.HttpServer;
import com.sun.net.httpserver.HttpHandler;
import com.sun.net.httpserver.HttpExchange;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetSocketAddress;
import java.nio.charset.StandardCharsets;

public class Server {

    public static void main(String[] args) throws Exception {
        int port = 8080;

        HttpServer server = HttpServer.create(new InetSocketAddress(port), 0);
        server.createContext("/rfid", new RfidHandler());
        server.setExecutor(null);
        server.start();

        System.out.println("RFID-server startad på port " + port);
    }

    static class RfidHandler implements HttpHandler {

        @Override
        public void handle(HttpExchange exchange) throws IOException {

            // Tillåt endast POST
            if (!exchange.getRequestMethod().equalsIgnoreCase("POST")) {
                exchange.sendResponseHeaders(405, -1);
                return;
            }

            // Läs data från ESP32
            InputStream body = exchange.getRequestBody();
            String data = new String(body.readAllBytes(), StandardCharsets.UTF_8);

            // Logga till fil (NY FUNKTIONALITET)
            RfidLogger.log(data);

            // Visa i terminalen
            System.out.println(" Data från ESP32: " + data);

            // Skicka svar till ESP32
            String response = "UID mottagen";
            exchange.sendResponseHeaders(200, response.length());

            OutputStream os = exchange.getResponseBody();
            os.write(response.getBytes());
            os.close();
        }
    }
}*/