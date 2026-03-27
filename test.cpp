#include <gtkmm.h>
#include <cairomm/context.h>
#include <vector>
#include <string>
#include <memory>
#include <cmath>
#include <iostream>
class Node {
public:
    double x, y, w, h;
    std::string title;

    Node(double x, double y, double w, double h, std::string t) 
        : x(x), y(y), w(w), h(h), title(t) {}
    
    virtual void draw(const Cairo::RefPtr<Cairo::Context>& cr) = 0;
    virtual ~Node() {}

protected:
    // Moviendo funciones comunes aquí evitas repetir código
    void drawInput(const Cairo::RefPtr<Cairo::Context>& cr, double px, double py, std::string name) {
        cr->set_source_rgb(0.9, 0.9, 0.1);
        cr->arc(px, py, 5, 0, 2 * M_PI);
        cr->fill_preserve();
        cr->set_source_rgb(0, 0, 0);
        cr->set_line_width(2.0);
        cr->stroke();

        cr->set_source_rgb(1, 1, 1);
        cr->move_to(px + 12, py + 5);
        cr->show_text(name);
    }

    void drawOutput(const Cairo::RefPtr<Cairo::Context>& cr, double px, double py, std::string name) {
        cr->set_source_rgb(0.6, 0.1, 0.1);
        cr->arc(px, py, 5, 0, 2 * M_PI);
        cr->fill_preserve();
        cr->set_source_rgb(0, 0, 0);
        cr->stroke();

        cr->set_source_rgb(1, 1, 1);
        cr->move_to(px - 55, py + 5);
        cr->show_text(name);
    }

    void widget_text(const Cairo::RefPtr<Cairo::Context>& cr, std::string name, double px, double py) {
        cr->set_source_rgb(1, 1, 1);
        cr->move_to(px, py);
        cr->show_text(name);
    }
};

class node_suma : public Node {
public: 
    node_suma(double x, double y, std::string title)
        : Node(x, y, 120, 170, title) {} 

    void draw(const Cairo::RefPtr<Cairo::Context>& cr) override {
        cr->save();
        // Sombra
        cr->set_source_rgba(0, 0, 0, 0.5);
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
        // Título
        cr->set_source_rgb(1, 1, 1);
        cr->select_font_face("Sans", Cairo::FONT_SLANT_NORMAL, Cairo::FONT_WEIGHT_BOLD);
        cr->set_font_size(14);
        cr->move_to(x + 10, y + 18);
        cr->show_text(title);

        drawOutput(cr, x + w, y + 45, "suma");
        drawInput(cr, x, y + 85, "valorA");
        widget_text(cr,"0", x + 12, y + 110);
        drawInput(cr, x, y + 125, "valorB");
        widget_text(cr,"0", x + 12, y + 150);
        cr->restore();
    }
};

class node_numero : public Node {
public: 
    node_numero(double x, double y, std::string title)
        : Node(x, y, 120, 130, title) {}

    void draw(const Cairo::RefPtr<Cairo::Context>& cr) override {
        cr->save();
        cr->set_source_rgba(0, 0, 0, 0.5);
        cr->rectangle(x + 3, y + 3, w, h); cr->fill();
        cr->set_source_rgb(0.15, 0.15, 0.15);
        cr->rectangle(x, y, w, h); cr->fill();
        cr->set_source_rgb(0.1, 0.4, 0.6);
        cr->rectangle(x, y, w, 25); cr->fill();

        cr->set_source_rgb(1, 1, 1);
        cr->select_font_face("Sans", Cairo::FONT_SLANT_NORMAL, Cairo::FONT_WEIGHT_BOLD);
        cr->set_font_size(14);    
        cr->move_to(x + 10, y + 18);
        cr->show_text(title);

        drawOutput(cr, x + w, y + 45, "salida");
        widget_text(cr, "valor", x + 12, y + 90);
        widget_text(cr,"0", x + 12, y + 112);
        cr->restore();
    }
};

class NodeCanvas : public Gtk::DrawingArea {
    std::vector<std::unique_ptr<Node>> mis_nodos;
public:
    NodeCanvas() {
        set_can_focus(true);
        add_events(Gdk::BUTTON_PRESS_MASK | Gdk::BUTTON_RELEASE_MASK | Gdk::POINTER_MOTION_MASK);
        add_events(Gdk::KEY_PRESS_MASK);
        signal_key_press_event().connect(sigc::mem_fun(*this, &NodeCanvas::on_key_press));
        mis_nodos.push_back(std::make_unique<node_numero>(100, 100, "mi_numero"));
        mis_nodos.push_back(std::make_unique<node_suma>(400, 100, "mi_suma"));
    }

protected:
    // Función para dibujar curvas tipo "Bezier" entre nodos
    void draw_connection(const Cairo::RefPtr<Cairo::Context>& cr, double x1, double y1, double x2, double y2) {
        cr->save();
        cr->set_source_rgb(0.8, 0.8, 0.8);
        cr->set_line_width(2.0);
        cr->move_to(x1, y1);
        // Curva suave: control points en el eje X
        cr->curve_to(x1 + 50, y1, x2 - 50, y2, x2, y2);
        cr->stroke();
        cr->restore();
    }

    bool on_draw(const Cairo::RefPtr<Cairo::Context>& cr) override {
        cr->set_source_rgb(0.1, 0.1, 0.1);
        cr->paint();

        // Dibujar conexión (ejemplo manual entre los dos nodos creados)
        draw_connection(cr, 100 + 120, 100 + 45, 400, 100 + 85);

        for (auto& nodo : mis_nodos) {
            nodo->draw(cr);
        }
        return true;
    }
    bool on_key_press(GdkEventKey* key_event){
      if (key_event->keyval == GDK_KEY_F2){
        for (auto& nodo : mis_nodos) {
            if (nodo->title == "mi_numero"){
              std::cout<<"posX : "<<nodo->x<<std::endl;
            }
        }
	    return true;
      }
      return false;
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
