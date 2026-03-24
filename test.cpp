#include <gtkmm.h>
#include <cairomm/context.h>
#include <vector>
#include <string>

class Node {
public:
    double x, y, w, h;
    std::string title;

    Node(double x, double y, double w, double h, std::string t) 
        : x(x), y(y), w(w), h(h), title(t) {}
    
    // Método virtual puro: cada nodo hijo debe implementar su propio dibujo
    virtual void draw(const Cairo::RefPtr<Cairo::Context>& cr) = 0;
    virtual ~Node() {}
};
class node_suma: public Node {
ublic: 
    node_suma( double x , double y , std::string title)
    : Node(x , y , 120 , 170, title){} 
    void draw(const Cairo::RefPtr<Cairo::Context>& cr) override {
        cr->save(); // 1. Protegemos el estado del contexto
        
        double w = 120, h = 170;

        // --- SOMBRA (Dibujar primero) ---
        cr->set_source_rgba(0, 0, 0, 0.5);
        cr->rectangle(x + 3, y + 3, w, h);
        cr->fill();

        // --- CUERPO ---
        cr->set_source_rgb(0.15, 0.15, 0.15);
        cr->rectangle(x, y, w, h);
        cr->fill();

        // --- CABECERA ---
        cr->set_source_rgb(0.1, 0.4, 0.6);
        cr->rectangle(x, y, w, 25);
        cr->fill();

        // --- TEXTO TÍTULO ---
        cr->set_source_rgb(1, 1, 1);
        cr->select_font_face("Sans", Cairo::FONT_SLANT_NORMAL, Cairo::FONT_WEIGHT_BOLD);
        cr->set_font_size(16);
        cr->move_to(x + 10, y + 18);
        cr->show_text(title);

        // --- SOCKETS Y WIDGETS ---
        // Nota: Ya no necesitas cr->stroke() sueltos entre llamadas, 
        // cada función interna ya maneja su propio stroke.
        
        drawOutput(cr, x + w, y + 45, "suma");
        widget_text(cr, "0", x + 100, y + 65);

        drawInut(cr, x, y + 85, "valorA");
        widget_text(cr, "0", x + 10, y + 105);

        drawInut(cr, x, y + 125, "valorB");
        widget_text(cr, "0", x + 10, y + 145);

        cr->restore(); // 2. Devolvemos el contexto como estaba
    }   
    protected: 
        void drawInut(const Cairo::RefPtr<Cairo::Context>& cr, double x, double y, std::string name) {
            // Círculo del socket
            cr->set_source_rgb(0.9, 0.9, 0.1);
            cr->arc(x, y, 5, 0, 2 * M_PI);
            cr->fill_preserve();
            cr->set_source_rgb(0, 0, 0);
            cr->set_line_width(2.0);
            cr->stroke();

            // Texto del socket
            Cairo::TextExtents extents;
            cr->set_font_size(12);
            cr->get_text_extents(name, extents);
            cr->set_source_rgb(1, 1, 1);
            cr->move_to(x + 12, y + (extents.height / 2));
            cr->show_text(name);
        }
        void drawOutput(const Cairo::RefPtr<Cairo::Context>& cr, double x, double y, std::string name) {
            // Círculo del socket
            cr->set_source_rgb(0.6, 0.1, 0.1);
            cr->arc(x , y, 5, 0, 2 * M_PI);
            cr->fill_preserve();
            cr->set_source_rgb(0, 0, 0);
            cr->set_line_width(2.0);
            cr->stroke();

            // Texto del socket
            Cairo::TextExtents extents;
            cr->set_font_size(12);
            cr->get_text_extents(name, extents);
            cr->set_source_rgb(1, 1, 1);
            cr->move_to(x - 45, y + (extents.height / 2));
            cr->show_text(name);
        }
        void widget_text(const Cairo::RefPtr<Cairo::Context>& cr , std::string name , double x , double y){
            Cairo::TextExtents local_tx;
            cr->set_font_size(12);
            cr->get_text_extents(name , local_tx);
            cr->move_to(x, y + local_tx.height/2);
            cr->set_source_rgb(1,1,1);
            cr->show_text(name);
        }
};
 
class node_numero : public Node {
public: 
    node_numero(double x , double y , std::string title){
        :Node (x , y ,120 , 100 , title){}
    void draw(const Cairo::RefPtr<Cairo::Context>& cr) override { 
        cr->save(); // Buena práctica para no ensuciar otros dibujos

        double w = 120, h = 100;
        // Sombra (corregido el orden: la sombra es la desplazada)
        cr->set_source_rgba(0, 0, 0, 0.4);
        cr->rectangle(x + 3, y + 3, w, h);
        cr->fill();

        // Cuerpo
        cr->set_source_rgb(0.15, 0.15, 0.15);
        cr->rectangle(x, y, w, h);
        cr->fill();

        // Cabecera
        cr->set_source_rgb(0.1, 0.4, 0.6);
        cr->rectangle(x, y, w, 25);
        cr->fill();

        // Texto Título
        cr->set_source_rgb(1, 1, 1);
        cr->move_to(x + 10, y + 18);
        cr->select_font_face("Sans", Cairo::FONT_SLANT_NORMAL, Cairo::FONT_WEIGHT_BOLD);
        cr->set_font_size(16);
        cr->show_text(title);

        // Socket de salida y textos
        drawOutput(cr, x + w, y + 45, "salida");
        widget_text(cr, "valor", x + 12, y + 65);
        widget_text(cr, "0", x + 12, y + 85);

        cr->restore();
    }   
    }
    protected: 
        void drawInut(const Cairo::RefPtr<Cairo::Context>& cr, double x, double y, std::string name) {
            // Círculo del socket
            cr->set_source_rgb(0.9, 0.9, 0.1);
            cr->arc(x, y, 5, 0, 2 * M_PI);
            cr->fill_preserve();
            cr->set_source_rgb(0, 0, 0);
            cr->set_line_width(2.0);
            cr->stroke();
            // Texto del socket
            Cairo::TextExtents extents;
            cr->set_font_size(12);
            cr->get_text_extents(name, extents);
            cr->set_source_rgb(1, 1, 1);
            cr->move_to(x + 12, y + (extents.height / 2));
            cr->show_text(name);
        }
        void drawOutput(const Cairo::RefPtr<Cairo::Context>& cr, double x, double y, std::string name) {
            // Círculo del socket
            cr->set_source_rgb(0.6, 0.1, 0.1);
            cr->arc(x , y, 5, 0, 2 * M_PI);
            cr->fill_preserve();
            cr->set_source_rgb(0, 0, 0);
            cr->set_line_width(2.0);
            cr->stroke();

            // Texto del socket
            Cairo::TextExtents extents;
            cr->set_font_size(12);
            cr->get_text_extents(name, extents);
            cr->set_source_rgb(1, 1, 1);
            cr->move_to(x - 50, y + (extents.height / 2));
            cr->show_text(name);
        }
        void widget_text(const Cairo::RefPtr<Cairo::Context>& cr , std::string name , double x , double y){
            Cairo::TextExtents local_tx;
            cr->set_font_size(12);
            cr->get_text_extents(name , local_tx);
            cr->move_to(x, y + local_tx.height/2);
            cr->set_source_rgb(1,1,1);
            cr->show_text(name);
        }
};
 
class NodeCanvas : public Gtk::DrawingArea {
    std::vector<std::unique_ptr<Node>> mis_nodos;
public:
    NodeCanvas() {
       // 1. Permitir que el widget reciba el foco para capturar el teclado
        set_can_focus(true);
        add_events(Gdk::KEY_PRESS_MASK);
        mis_nodos.push_back(std::make_unique<node_numero>(100,100,"mi_numero"));
        mis_nodos.push_back(std::make_unique<node_suma>(400,100,"mi_suma"));
    }

protected:
    bool on_draw(const Cairo::RefPtr<Cairo::Context>& cr) override {
        // Fondo
        cr->set_source_rgb(0.1, 0.1, 0.1);
        cr->paint();
        draw_connection(cr, 100 + 120 , 100 + 45 , 400, 100+ 85);
        for (auto& nodo : mis_nodos){
            nodo->draw(cr);
        }       
        return true;
    }
    void draw_connection(const Cairo::RefPtr<Cairo::Context>& cr, 
                         double x1, double y1, double x2, double y2) {
        cr->set_source_rgba(1, 1, 1, 0.8);
        cr->set_line_width(2.5);
        cr->move_to(x1, y1);
        
        // Calculamos el curvado
        double offset = std::abs(x2 - x1) / 2;
        cr->curve_to(x1 + offset, y1, x2 - offset, y2, x2, y2);
        cr->stroke();
    }
};
int main(int argc, char** argv) {
    auto app = Gtk::Application::create(argc, argv, "org.gtkmm.dynamic_nodes");
    Gtk::Window win;
    win.set_title("Presiona F2 para crear nodos");
    NodeCanvas canvas;
    win.add(canvas);
    canvas.show();
    // Importante: dar foco al canvas para que detecte teclas inmediatamente
    canvas.grab_focus(); 
    return app->run(win);
    }
